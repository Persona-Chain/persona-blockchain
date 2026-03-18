// Copyright (c) 2009-2010 Sphere of MyDAO
// Copyright (c) 2009-2016 The Hatch Core developers
// Copyright (c) 2017-2021 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <amount.h>
#include <serialize.h>

#include <cstdlib>
#include <ostream>
#include <string>
#include <type_traits>

/**
 * Fee rate in specks per kilobyte: Amount / kB
 */
class CFeeRate {
private:
    // unit is specks-per-1,000-bytes
    Amount nSpecksPerK;

public:
    /**
     * Fee rate of 0 specks per kB.
     */
    constexpr CFeeRate() : nSpecksPerK() {}
    explicit constexpr CFeeRate(const Amount _nSpecksPerK)
        : nSpecksPerK(_nSpecksPerK) {}

    /**
     * Constructor for a fee rate in specks per kB. The size in bytes must not
     * exceed (2^63 - 1)
     */
    CFeeRate(const Amount nFeePaid, size_t nBytes);

    /**
     * Return the fee in specks for the given size in bytes.
     */
    Amount GetFee(size_t nBytes) const;

    /**
     * Return the ceiling of a fee calculation in specks for the given size in
     * bytes.
     */
    Amount GetFeeCeiling(size_t nBytes) const;

    /**
     * Return the fee in specks for a size of 1000 bytes
     */
    Amount GetFeePerK() const { return GetFee(1000); }

    /**
     * Equality
     */
    friend constexpr bool operator==(const CFeeRate a, const CFeeRate b) {
        return a.nSpecksPerK == b.nSpecksPerK;
    }
    friend constexpr bool operator!=(const CFeeRate a, const CFeeRate b) {
        return !(a == b);
    }

    /**
     * Comparison
     */
    friend bool operator<(const CFeeRate &a, const CFeeRate &b) {
        return a.nSpecksPerK < b.nSpecksPerK;
    }
    friend bool operator>(const CFeeRate &a, const CFeeRate &b) {
        return a.nSpecksPerK > b.nSpecksPerK;
    }
    friend bool operator<=(const CFeeRate &a, const CFeeRate &b) {
        return a.nSpecksPerK <= b.nSpecksPerK;
    }
    friend bool operator>=(const CFeeRate &a, const CFeeRate &b) {
        return a.nSpecksPerK >= b.nSpecksPerK;
    }
    CFeeRate &operator+=(const CFeeRate &a) {
        nSpecksPerK += a.nSpecksPerK;
        return *this;
    }
    std::string ToString() const;

    SERIALIZE_METHODS(CFeeRate, obj) { READWRITE(obj.nSpecksPerK); }
};
