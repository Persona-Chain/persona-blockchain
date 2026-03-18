# Chainparams Constants

Utilities to generate chainparams constants that are compiled into the client
(see [src/chainparamsconstants.h](/src/chainparamsconstants.h).

The chainparams constants are fetched from hatchd, dumped to intermediate
files, and then compiled into [src/chainparamsconstants.h](/src/chainparamsconstants.h).
If you're running hatchd locally, the following instructions will work
out-of-the-box:

## Mainnet

```
hatchd
python3 make_chainparams.py > chainparams_main.txt
```

## Testnet3

```
hatchd --testnet
python3 make_chainparams.py -a 127.0.0.1:18892 > chainparams_test.txt
```

## Testnet4

```
hatchd --testnet4
python3 make_chainparams.py -a 127.0.0.1:28892 > chainparams_testnet4.txt
```

## Scalenet

```
hatchd --scalenet
python3 make_chainparams.py -a 127.0.0.1:38892 > chainparams_scalenet.txt
```

## Chipnet

```
hatchd --chipnet
python3 make_chainparams.py -a 127.0.0.1:48892 > chainparams_chipnet.txt
```

**Note**: Scalenet should not be updated since it already has the chainparams it
needs to be reorged back to height 10,000.  Without manually editing to comment-out
the sys.exit call, the above script will exit with an error message if executed
against a `hatchd` that is on scalenet.

## Build C++ Header File

```
python3 generate_chainparams_constants.py . > ../../../src/chainparamsconstants.h
```

## Testing

Updating these constants should be reviewed carefully, with a
reindex-chainstate, checkpoints=0, and assumevalid=0 to catch any defect that
causes rejection of blocks in the past history.
