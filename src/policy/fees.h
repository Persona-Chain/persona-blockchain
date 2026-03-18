// Copyright (c) 2009-2010 Sphere of MyDAO
// Copyright (c) 2009-2016 The Hatch Core developers
// Copyright (c) 2017-2021 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.
#pragma once

#include <amount.h>
#include <random.h>
#include <uint256.h>

#include <map>
#include <string>
#include <vector>

class CFeeRate;

// Minimum and Maximum values for tracking feerates
static constexpr Amount MIN_FEERATE(10 * SPECK);
static constexpr Amount MAX_FEERATE(int64_t(1e7) * SPECK);

// We have to lump transactions into buckets based on feerate, but we want to be
// able to give accurate estimates over a large range of potential feerates.
// Therefore it makes sense to exponentially space the buckets
/** Spacing of FeeRate buckets */
static const double FEE_SPACING = 1.1;

class FeeFilterRounder {
public:
    /** Create new FeeFilterRounder */
    explicit FeeFilterRounder(const CFeeRate &minIncrementalFee);

    /** Quantize a minimum fee for privacy purpose before broadcast **/
    Amount round(const Amount currentMinFee);

private:
    std::set<Amount> feeset;
    FastRandomContext insecure_rand;
};
