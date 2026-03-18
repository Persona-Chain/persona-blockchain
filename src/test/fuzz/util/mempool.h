// Copyright (c) 2022 The Hatch Core developers
// Copyright (c) 2024 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <txmempool.h> // for CTxMemPoolEntry

class FuzzedDataProvider;

[[nodiscard]]
CTxMemPoolEntry ConsumeTxMemPoolEntry(FuzzedDataProvider& fuzzed_data_provider, const CTransaction& tx) noexcept;
