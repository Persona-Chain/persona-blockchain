// Copyright (c) 2011-2014 The Hatch Core developers
// Copyright (c) 2017-2022 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <key_io.h>

#include <QValidator>

/**
 * Persona Chain address entry widget validator, checks for valid characters and
 * removes some whitespace.
 */
class HatchAddressEntryValidator : public QValidator {
    Q_OBJECT

public:
    explicit HatchAddressEntryValidator(QObject *parent);

    State validate(QString &input, int &pos) const override;
};

/** Persona Chain address widget validator, checks for a valid Persona Chain address.
 */
class HatchAddressCheckValidator : public QValidator {
    Q_OBJECT

public:
    explicit HatchAddressCheckValidator(QWidget *parent);

    /** @name Methods overridden from QValidator
    @{*/
    State validate(QString &input, int &pos) const override;
    void fixup(QString &input) const override;
    /*@}*/

private:
    bool GetLegacyAddressUseAuth(const CTxDestination &destination) const;
    bool GetLegacyAddressConversionAuth(const QString &original,
                                        const QString &normalized) const;
    QWidget* parentWidget() const;
};
