Persona Chain
=================

The goal of Persona Chain is to create sound money that is usable by everyone
in the world.

how to build full node "build-node using unix"
==============================================
```bash
sudo apt-get install build-essential cmake git libboost-chrono-dev libboost-filesystem-dev libboost-test-dev libboost-thread-dev libevent-dev libminiupnpc-dev libssl-dev libzmq3-dev help2man ninja-build python3 clang-tidy libminiupnpc-dev libdb++-dev qttools5-dev qttools5-dev-tools qtbase5-dev protobuf-compiler libprotobuf-dev libqrcodegen-dev pkg-config libtool autoconf automake libevent-dev ca-certificates libcurl4-openssl-dev apt-utils dos2unix libgmp-dev libnatpmp-dev libqrencode-dev
```

```bash
git clone https://github.com/Persona-Chain/persona-blockchain.git

cd persona-blockchain

mkdir build

cd build

cmake -GNinja  .. -DBUILD_PERSONA_QT=OFF -DENABLE_UPNP=OFF -DENABLE_MAN=OFF -DBUILD_PERSONA_SEEDER=OFF -DBUILD_PERSONA_ZMQ=ON

find ../ -name "*.sh" -exec dos2unix {} \; -exec chmod +x {} \;

find ../ -name "*.py" -exec dos2unix {} \; -exec chmod +x {} \;

ninja
```


License
-------

Persona Chain is released under the terms of the MIT license. See
[COPYING](COPYING) for more information or see
[https://opensource.org/licenses/MIT](https://opensource.org/licenses/MIT).

This product includes software developed by the OpenSSL Project for use in the
[OpenSSL Toolkit](https://www.openssl.org/), cryptographic software written by
[Eric Young](mailto:eay@cryptsoft.com), and UPnP software written by Thomas
Bernard.



Disclosure Policy
-----------------

We have a [Disclosure Policy](DISCLOSURE_POLICY.md) for responsible disclosure
of security issues.

Further info
------------

See [doc/README.md](doc/README.md) for further info on installation, building,
development and more.
