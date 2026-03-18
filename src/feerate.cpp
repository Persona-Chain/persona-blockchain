// Copyright (c) 2009-2010 Sphere of MyDAO
// Copyright (c) 2009-2016 The Hatch Core developers
// Copyright (c) 2017-2019 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <feerate.h>

#include <amount.h>
#include <tinyformat.h>

CFeeRate::CFeeRate(const Amount nFeePaid, size_t nBytes_) {
    assert(nBytes_ <= uint64_t(std::numeric_limits<int64_t>::max()));
    int64_t nSize = int64_t(nBytes_);

    if (nSize > 0) {
        nSpecksPerK = 1000 * nFeePaid / nSize;
    } else {
        nSpecksPerK = Amount::zero();
    }
}

template <bool ceil>
static Amount GetFee(size_t nBytes_, Amount nSpecksPerK) {
    assert(nBytes_ <= uint64_t(std::numeric_limits<int64_t>::max()));
    int64_t nSize = int64_t(nBytes_);

    // Ensure fee is rounded up when truncated if ceil is true.
    Amount nFee = Amount::zero();
    if (ceil) {
        nFee = Amount(nSize * nSpecksPerK % 1000 > Amount::zero()
                          ? nSize * nSpecksPerK / 1000 + SPECK
                          : nSize * nSpecksPerK / 1000);
    } else {
        nFee = nSize * nSpecksPerK / 1000;
    }

    if (nFee == Amount::zero() && nSize != 0) {
        if (nSpecksPerK > Amount::zero()) {
            nFee = SPECK;
        }
        if (nSpecksPerK < Amount::zero()) {
            nFee = -SPECK;
        }
    }

    return nFee;
}

Amount CFeeRate::GetFee(size_t nBytes) const {
    return ::GetFee<false>(nBytes, nSpecksPerK);
}

Amount CFeeRate::GetFeeCeiling(size_t nBytes) const {
    return ::GetFee<true>(nBytes, nSpecksPerK);
}

std::string CFeeRate::ToString() const {
    return strprintf("%d.%08d %s/kB", nSpecksPerK / COIN,
                     (nSpecksPerK % COIN) / SPECK, CURRENCY_UNIT);
}
