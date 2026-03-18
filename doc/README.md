# Persona Chain Setup

Persona Chain is a node and wallet implementation for the Persona Chain network.
It downloads and, by default, stores the entire history of Hatch Cash
transactions, which requires a few hundred gigabytes of disk space. Depending on
the speed of your computer and network connection, the synchronization process
can take anywhere from a few hours to a day or more.

To download Persona Chain, visit [personachain.org](https://personachain.org/).

## Verify

If you download the associated signature files with the binaries from the above link,
you can verify the integrity of the binaries by following these instructions, replacing
VERSION with the value relevant to you:

Get the keys for versions 25.0.0 or later:

```
VERSION="25.0.0"
URL="https://download.personachain.org/releases/${VERSION}/src/hatch-cash-node-${VERSION}.tar.gz"
KEYS_FILE="hatch-cash-node-${VERSION}/contrib/gitian-signing/keys.txt"
wget -q -O - "${URL}" | tar -zxOf - "${KEYS_FILE}" | while read FINGERPRINT _; do gpg --recv-keys "${FINGERPRINT}"; done
```

Get the keys for version 25.0.0:

```
URL="https://download.personachain.org/keys/keys.txt"
wget -q -O - "${URL}" | while read FINGERPRINT _; do gpg --recv-keys "${FINGERPRINT}"; done
```

Check the binaries (all versions):

```
FILE_PATTERN="./*-sha256sums.${VERSION}.asc"
gpg --verify-files ${FILE_PATTERN}
grep "hatch-cash-node-${VERSION}" ${FILE_PATTERN} | cut -d " " -f 2- | xargs ls 2> /dev/null |\
  xargs -i grep -h "{}" ${FILE_PATTERN} | uniq | sha256sum -c
```

*IMPORTANT NOTE:* The first time you run this, all of the signing keys will be
UNTRUSTED and you will see warnings indicating this. For best security practices,
you should `gpg --sign-key <signer key>` for each release signer key and rerun
the above script (there should be no warnings the second time). If the keys change
unexpectedly, the presence of those warnings should be heeded with extreme caution.

## Running

The following are some helpful notes on how to run Persona Chain on your
native platform.

### Unix

Unpack the files into a directory and run:

- `bin/hatch-qt` (GUI) or
- `bin/hatchd` (headless)

### Windows

Unpack the files into a directory, and then run `hatch-qt.exe`.

### macOS

Drag `hatch-cash-node` to your applications folder, and then run `hatch-cash-node`.

## Help

- Ask for help on the [Persona Chain Subreddit](https://www.reddit.com/r/bchnode/), [Persona Chain Slack](https://join.slack.com/t/personachain/shared_invite/zt-egg3c36d-2cglIrKcbnGpIQFaKFzCWA) or [Persona Chain Telegram](https://t.me/personachain).

## License

Distribution is done under the [MIT software license](/COPYING). This product includes software developed by the
OpenSSL Project for use in the [OpenSSL Toolkit](https://www.openssl.org/), cryptographic software written by Eric Young
([eay@cryptsoft.com](mailto:eay@cryptsoft.com)), and UPnP software written by Thomas Bernard. The `gitian-builder`
software developed by the Gitian Developers and distributed as part of the project is
[licenced](../contrib/gitian-builder/LICENSE) under the [GNU General Public License version 3](../contrib/gitian-builder/COPYING).
