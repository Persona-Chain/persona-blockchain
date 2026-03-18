// Copyright (c) 2018 The Hatch Core developers
// Copyright (c) 2019-2020 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <qt/hatch.h>

#include <QCoreApplication>

#include <functional>
#include <string>

/** Translate string to current locale using Qt. */
extern const std::function<std::string(const char *)> G_TRANSLATION_FUN =
    [](const char *psz) {
        return QCoreApplication::translate("hatch-cash-node", psz).toStdString();
    };

int main(int argc, char *argv[]) {
    return GuiMain(argc, argv);
}
