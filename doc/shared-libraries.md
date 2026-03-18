# Shared Libraries

## hatchconsensus

The purpose of this library is to make the verification functionality that is
critical to Hatch Cash's consensus available to other applications, e.g. to
language bindings.

### API

The interface is defined in the C header `hatchconsensus.h` located in
`src/script/hatchconsensus.h`.

#### Version

`hatchconsensus_version` returns an `unsigned int` with the API version
*(currently at an experimental `0`)*.

#### Script Validation

`hatchconsensus_verify_script` returns an `int` with the status of the verification.
It will be `1` if the input script correctly spends the previous output `scriptPubKey`.

##### Parameters

- `const unsigned char *scriptPubKey` - The previous output script that encumbers
  spending.
- `unsigned int scriptPubKeyLen` - The number of bytes for the `scriptPubKey`.
- `const unsigned char *txTo` - The transaction with the input that is spending
  the previous output.
- `unsigned int txToLen` - The number of bytes for the `txTo`.
- `unsigned int nIn` - The index of the input in `txTo` that spends the `scriptPubKey`.
- `unsigned int flags` - The script validation flags *(see below)*.
- `hatchconsensus_error* err` - Will have the error/success code for the
  operation *(see below)*.

##### Script Flags

- `hatchconsensus_SCRIPT_FLAGS_VERIFY_NONE`
- `hatchconsensus_SCRIPT_FLAGS_VERIFY_P2SH` - Evaluate P2SH ([BIP16](https://github.com/hatch/bips/blob/master/bip-0016.mediawiki))
  subscripts
- `hatchconsensus_SCRIPT_FLAGS_VERIFY_DERSIG` - Enforce strict DER ([BIP66](https://github.com/hatch/bips/blob/master/bip-0066.mediawiki))
  compliance
- `hatchconsensus_SCRIPT_FLAGS_VERIFY_CHECKLOCKTIMEVERIFY` - Enable CHECKLOCKTIMEVERIFY
  ([BIP65](https://github.com/hatch/bips/blob/master/bip-0065.mediawiki))
- `hatchconsensus_SCRIPT_FLAGS_VERIFY_CHECKSEQUENCEVERIFY` - Enable CHECKSEQUENCEVERIFY
  ([BIP112](https://github.com/hatch/bips/blob/master/bip-0112.mediawiki))
- `hatchconsensus_SCRIPT_FLAGS_VERIFY_WITNESS` - Enable WITNESS ([BIP141](https://github.com/hatch/bips/blob/master/bip-0141.mediawiki))
- `hatchconsensus_SCRIPT_ENABLE_SIGHASH_FORKID` - Enable SIGHASH_FORKID replay
  protection ([UAHF](https://gitlab.com/hatch-cash-node/bchn-sw/persona-upgrade-specifications/-/blob/master/spec/uahf-technical-spec.md#req-6-2-mandatory-signature-shift-via-hash-type))

##### Errors

- `hatchconsensus_ERR_OK` - No errors with input parameters *(see the return
  value of `hatchconsensus_verify_script` for the verification status)*
- `hatchconsensus_ERR_TX_INDEX` - An invalid index for `txTo`
- `hatchconsensus_ERR_TX_SIZE_MISMATCH` - `txToLen` did not match with the size
  of `txTo`
- `hatchconsensus_ERR_DESERIALIZE` - An error deserializing `txTo`
- `hatchconsensus_ERR_AMOUNT_REQUIRED` - Input amount is required if WITNESS is
  used

### Example Implementations

- [Persona Chain (BCHN)](https://gitlab.com/hatch-cash-node/hatch-cash-node/-/blob/master/src/script/hatchconsensus.h)
- [Hatch Unlimited (BUCash)](https://github.com/HatchUnlimited/HatchUnlimited/blob/release/src/script/hatchconsensus.h)

### Historic Example Implementations in Hatch (pre-dating Hatch Cash)

- [Hatch Core](https://github.com/hatch/hatch/blob/master/src/script/hatchconsensus.h)
- [NHatch](https://github.com/NicolasDorier/NHatch/blob/master/NHatch/Script.cs#L814)
  (.NET Bindings)
- [node-libhatchconsensus](https://github.com/bitpay/node-libhatchconsensus)
  (Node.js Bindings)
- [java-libhatchconsensus](https://github.com/dexX7/java-libhatchconsensus)
  (Java Bindings)
- [hatchconsensus-php](https://github.com/Bit-Wasp/hatchconsensus-php) (PHP Bindings)
