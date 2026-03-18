#!/usr/bin/env bash
export LC_ALL=C
set -e
docker build --no-cache -t personachain/buildenv:debian-v5 .
#docker push personachain/buildenv:debian-v5
