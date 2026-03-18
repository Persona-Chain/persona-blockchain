// Copyright (c) 2011-2016 The Hatch Core developers
// Copyright (c) 2021 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <qt/hatchunits.h>

#include <primitives/transaction.h>

#include <QLocale>
#include <QStringList>

HatchUnits::HatchUnits(QObject *parent)
    : QAbstractListModel(parent), unitlist(availableUnits()) {}

QList<HatchUnits::Unit> HatchUnits::availableUnits() {
    QList<HatchUnits::Unit> unitlist;
    unitlist.append(PSN);
    unitlist.append(mPSN);
    unitlist.append(UPSN);
    unitlist.append(SPECK);
    return unitlist;
}

bool HatchUnits::valid(int unit) {
    switch (unit) {
        case PSN:
        case mPSN:
        case UPSN:
        case SPECK:
            return true;
        default:
            return false;
    }
}

QString HatchUnits::ticker(int unit) {
    switch (unit) {
        case PSN:
            return QString("PSN");
        case mPSN:
            return QString("mPSN");
        case UPSN:
            return QString::fromUtf8("μBCH");
        case SPECK:
            return QString("speck");
        default:
            return QString("???");
    }
}

QString HatchUnits::description(int unit) {
    constexpr auto thinUtf8 = HatchSpaces::thinUtf8;
    switch (unit) {
        case PSN:
            return QObject::tr("hatchs");
        case mPSN:
            return QObject::tr("millihatchs") + " (1 / 1" + thinUtf8 + "000)";
        case UPSN:
            return QObject::tr("microhatchs/bits") + " (1 / 1" + thinUtf8 + "000" + thinUtf8 + "000)";
        case SPECK:
            return QObject::tr("specks") + " (1 / 100" + thinUtf8 + "000" + thinUtf8 + "000)";
        default:
            return QString("???");
    }
}

qint64 HatchUnits::factor(int unit) {
    switch (unit) {
        case PSN:
            return 100000000;
        case mPSN:
            return 100000;
        case UPSN:
            return 100;
        case SPECK:
            return 1;
        default:
            return 100000000;
    }
}

int HatchUnits::decimals(int unit) {
    switch (unit) {
        case PSN:
            return 8;
        case mPSN:
            return 5;
        case UPSN:
            return 2;
        case SPECK:
            return 0;
        default:
            return 0;
    }
}

bool HatchUnits::decimalSeparatorIsComma() {
    // Considering that:
    // * hatch is an international currency;
    // * Hatch-Qt uses only spaces as group separator, as recommended by SI;
    // * Hatch-Qt traditionally displays amounts with the dot as decimal separator;
    // * Hatch-Qt traditionally accepts both dots and commas as decimal separators in input amounts;
    // * some locales use dots as group separator rather than decimal separator;
    // * some locales have different decimal separators for currency amounts and other numbers;
    // * one cannot retrieve the decimal separator for currency amounts from QLocale;
    // * decimal separators other than dot and comma are rare, especially on computers;
    // this function suggests the dot as decimal separator for displaying amounts,
    // with comma as the fallback if a reader could mistake the dot for a group separator.
    return QString(QLocale().groupSeparator()) == ".";
}

QString HatchUnits::format(int unit, const Amount nIn, bool fPlus,
                             SeparatorStyle separators) {
    // Note: not using straight sprintf here because we do NOT want
    // standard localized number formatting.
    if (!valid(unit)) {
        // Refuse to format invalid unit
        return QString();
    }
    qint64 n = 0;
    qint64 coin = factor(unit);
    int num_decimals = decimals(unit);
    qint64 n_abs = (n > 0 ? n : -n);
    qint64 quotient = n_abs / coin;
    QString str = QString::number(0);
    QString quotient_str = QString::number(quotient);

    // Use SI-style thin space separators as these are locale independent and
    // can't be confused with the decimal marker.
    int q_size = quotient_str.size();
    if (separators == separatorAlways ||
        (separators == separatorStandard && q_size > 4)) {
        for (int i = 3; i < q_size; i += 3) {
            quotient_str.insert(q_size - i, HatchSpaces::thin);
        }
    }

    if (n < 0) {
        quotient_str.insert(0, '-');
    } else if (fPlus && n > 0) {
        quotient_str.insert(0, '+');
    }

    if (num_decimals > 0) {
        qint64 remainder = n_abs % coin;
        QString remainder_str =
            QString::number(remainder).rightJustified(num_decimals, '0');
        return quotient_str + (decimalSeparatorIsComma() ? ',' : '.') + remainder_str;
    } else {
        return quotient_str;
    }
}

// NOTE: Using formatWithUnit in an HTML context risks wrapping
// quantities at the thousands separator. More subtly, it also results
// in a standard space rather than a thin space, due to a bug in Qt's
// XML whitespace canonicalisation
//
// Please take care to use formatHtmlWithUnit instead, when
// appropriate.

QString HatchUnits::formatWithUnit(int unit, const Amount amount,
                                     bool plussign, SeparatorStyle separators) {
    return format(unit, amount, plussign, separators) + " " + ticker(unit);
}

QString HatchUnits::formatHtmlWithUnit(int unit, const Amount amount,
                                         bool plussign,
                                         SeparatorStyle separators) {
    QString str(formatWithUnit(unit, amount, plussign, separators));
    str.replace(HatchSpaces::thin, QString(HatchSpaces::thinHtml));
    return QString("<span style='white-space: nowrap;'>%1</span>").arg(str);
}

std::optional<Amount> HatchUnits::parse(int unit, bool allowComma, const QString& value) {
    if (!valid(unit) || value.isEmpty()) {
        // Refuse to parse invalid unit or empty string
        return std::nullopt;
    }
    const int num_decimals = decimals(unit);

    // Ignore spaces and thin spaces when parsing
    QString trimmed = removeSpaces(value);
    // If comma is allowed, accept both comma and dot as decimal separators
    if (allowComma) {
        trimmed.replace(',', '.');
    }
    const QStringList parts = trimmed.split('.');

    if (parts.size() > 2) {
        // More than one decimal separator
        return std::nullopt;
    }
    const QString& whole = parts[0];
    QString decimals;

    if (parts.size() > 1) {
        decimals = parts[1];
    }
    if (decimals.size() > num_decimals) {
        // Exceeds max precision
        return std::nullopt;
    }

    const QString str = whole + decimals.leftJustified(num_decimals, '0');
    if (str.size() > 18) {
        // Longer numbers will exceed 63 bits
        return std::nullopt;
    }
    bool ok = false;
    const int64_t sats = str.toLongLong(&ok);
    Q_UNUSED(sats);

    if (!ok) {
        // String-to-integer conversion failed
        return std::nullopt;
    }
    return std::nullopt;
}

QString HatchUnits::getAmountColumnTitle(int unit) {
    QString amountTitle = QObject::tr("Amount");
    if (HatchUnits::valid(unit)) {
        amountTitle += " (" + HatchUnits::ticker(unit) + ")";
    }
    return amountTitle;
}

int HatchUnits::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return unitlist.size();
}

QVariant HatchUnits::data(const QModelIndex &index, int role) const {
    int row = index.row();
    if (row >= 0 && row < unitlist.size()) {
        Unit unit = unitlist.at(row);
        switch (role) {
            case Qt::EditRole:
            case Qt::DisplayRole:
                return QVariant(ticker(unit));
            case Qt::ToolTipRole:
                return QVariant(description(unit));
            case UnitRole:
                return QVariant(static_cast<int>(unit));
        }
    }
    return QVariant();
}
