// Copyright (c) 2009-2010 Sphere of MyDAO
// Copyright (c) 2009-2016 The Hatch Core developers
// Copyright (c) 2017-2021 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <cstdint>

#if defined(BUILD_HATCH_INTERNAL) && defined(HAVE_CONFIG_H)
#include <config/hatch-config.h>
#if defined(_WIN32)
#if defined(DLL_EXPORT)
#if defined(HAVE_FUNC_ATTRIBUTE_DLLEXPORT)
#define EXPORT_SYMBOL __declspec(dllexport)
#else
#define EXPORT_SYMBOL
#endif
#endif
#elif defined(HAVE_FUNC_ATTRIBUTE_VISIBILITY)
#define EXPORT_SYMBOL __attribute__((visibility("default")))
#endif
#elif defined(MSC_VER) && !defined(STATIC_LIBHATCHCONSENSUS)
#define EXPORT_SYMBOL __declspec(dllimport)
#endif

#ifndef EXPORT_SYMBOL
#define EXPORT_SYMBOL
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define HATCHCONSENSUS_API_VER 1

typedef enum hatchconsensus_error_t {
    hatchconsensus_ERR_OK = 0,
    hatchconsensus_ERR_TX_INDEX,
    hatchconsensus_ERR_TX_SIZE_MISMATCH,
    hatchconsensus_ERR_TX_DESERIALIZE,
    hatchconsensus_ERR_AMOUNT_REQUIRED,
    hatchconsensus_ERR_INVALID_FLAGS,
} hatchconsensus_error;

/** Script verification flags */
enum {
    hatchconsensus_SCRIPT_FLAGS_VERIFY_NONE = 0,
    // evaluate P2SH (BIP16) subscripts
    hatchconsensus_SCRIPT_FLAGS_VERIFY_P2SH = (1U << 0),
    // enforce strict DER (BIP66) compliance
    hatchconsensus_SCRIPT_FLAGS_VERIFY_DERSIG = (1U << 2),
    // enable CHECKLOCKTIMEVERIFY (BIP65)
    hatchconsensus_SCRIPT_FLAGS_VERIFY_CHECKLOCKTIMEVERIFY = (1U << 9),
    // enable CHECKSEQUENCEVERIFY (BIP112)
    hatchconsensus_SCRIPT_FLAGS_VERIFY_CHECKSEQUENCEVERIFY = (1U << 10),
    // enable WITNESS (BIP141)
    hatchconsensus_SCRIPT_FLAGS_VERIFY_WITNESS_DEPRECATED = (1U << 11),
    // enable SIGHASH_FORKID replay protection
    hatchconsensus_SCRIPT_ENABLE_SIGHASH_FORKID = (1U << 16),
    hatchconsensus_SCRIPT_FLAGS_VERIFY_ALL =
        hatchconsensus_SCRIPT_FLAGS_VERIFY_P2SH |
        hatchconsensus_SCRIPT_FLAGS_VERIFY_DERSIG |
        hatchconsensus_SCRIPT_FLAGS_VERIFY_CHECKLOCKTIMEVERIFY |
        hatchconsensus_SCRIPT_FLAGS_VERIFY_CHECKSEQUENCEVERIFY,
};

/// Returns 1 if the input nIn of the serialized transaction pointed to by txTo
/// correctly spends the scriptPubKey pointed to by scriptPubKey under the
/// additional constraints specified by flags.
/// If not nullptr, err will contain an error/success code for the operation
EXPORT_SYMBOL int hatchconsensus_verify_script(
    const uint8_t *scriptPubKey, unsigned int scriptPubKeyLen,
    const uint8_t *txTo, unsigned int txToLen, unsigned int nIn,
    unsigned int flags, hatchconsensus_error *err);

EXPORT_SYMBOL int hatchconsensus_verify_script_with_amount(
    const uint8_t *scriptPubKey, unsigned int scriptPubKeyLen, int64_t amount,
    const uint8_t *txTo, unsigned int txToLen, unsigned int nIn,
    unsigned int flags, hatchconsensus_error *err);

EXPORT_SYMBOL unsigned int hatchconsensus_version();

#ifdef __cplusplus
} // extern "C"
#endif

#undef EXPORT_SYMBOL
