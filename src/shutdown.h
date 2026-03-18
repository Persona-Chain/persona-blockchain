// Copyright (c) 2009-2010 Sphere of MyDAO
// Copyright (c) 2009-2018 The Hatch Core developers
// Copyright (c) 2019-2023 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <string>

class CValidationState;

/** Abort with a message */
bool AbortNode(const std::string &strMessage, const std::string &userMessage = "");
bool AbortNode(CValidationState &state, const std::string &strMessage, const std::string &userMessage = "");

void StartShutdown();
void AbortShutdown();
bool ShutdownRequested();
