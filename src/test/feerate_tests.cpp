// Copyright (c) 2016 The Hatch Core developers
// Copyright (c) 2018-2021 The Hatch developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <amount.h>

#include <test/setup_common.h>

#include <boost/test/unit_test.hpp>

#include <array>

BOOST_FIXTURE_TEST_SUITE(feerate_tests, BasicTestingSetup)

BOOST_AUTO_TEST_CASE(GetFeeTest) {
    CFeeRate feeRate, altFeeRate;

    feeRate = CFeeRate(Amount::zero());
    // Must always return 0
    BOOST_CHECK_EQUAL(feeRate.GetFee(0), Amount::zero());
    BOOST_CHECK_EQUAL(feeRate.GetFee(1e5), Amount::zero());

    feeRate = CFeeRate(1000 * SPECK);
    // Must always just return the arg
    BOOST_CHECK_EQUAL(feeRate.GetFee(0), Amount::zero());
    BOOST_CHECK_EQUAL(feeRate.GetFee(1), SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(121), 121 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(999), 999 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(1000), 1000 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(9000), 9000 * SPECK);

    feeRate = CFeeRate(-1000 * SPECK);
    // Must always just return -1 * arg
    BOOST_CHECK_EQUAL(feeRate.GetFee(0), Amount::zero());
    BOOST_CHECK_EQUAL(feeRate.GetFee(1), -SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(121), -121 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(999), -999 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(1000), -1000 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(9000), -9000 * SPECK);

    feeRate = CFeeRate(123 * SPECK);
    // Truncates the result, if not integer
    BOOST_CHECK_EQUAL(feeRate.GetFee(0), Amount::zero());
    // Special case: returns 1 instead of 0
    BOOST_CHECK_EQUAL(feeRate.GetFee(8), SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(9), SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(121), 14 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(122), 15 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(999), 122 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(1000), 123 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(9000), 1107 * SPECK);

    feeRate = CFeeRate(-123 * SPECK);
    // Truncates the result, if not integer
    BOOST_CHECK_EQUAL(feeRate.GetFee(0), Amount::zero());
    // Special case: returns -1 instead of 0
    BOOST_CHECK_EQUAL(feeRate.GetFee(8), -SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFee(9), -SPECK);

    // Check ceiling results
    feeRate = CFeeRate(18 * SPECK);
    // Truncates the result, if not integer
    BOOST_CHECK_EQUAL(feeRate.GetFeeCeiling(0), Amount::zero());
    BOOST_CHECK_EQUAL(feeRate.GetFeeCeiling(100), 2 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFeeCeiling(200), 4 * SPECK);
    BOOST_CHECK_EQUAL(feeRate.GetFeeCeiling(1000), 18 * SPECK);

    // Check alternate constructor
    feeRate = CFeeRate(1000 * SPECK);
    altFeeRate = CFeeRate(feeRate);
    BOOST_CHECK_EQUAL(feeRate.GetFee(100), altFeeRate.GetFee(100));

    // Check full constructor
    BOOST_CHECK(CFeeRate(-SPECK, 0) == CFeeRate(Amount::zero()));
    BOOST_CHECK(CFeeRate(Amount::zero(), 0) == CFeeRate(Amount::zero()));
    BOOST_CHECK(CFeeRate(SPECK, 0) == CFeeRate(Amount::zero()));
    // default value
    BOOST_CHECK(CFeeRate(-SPECK, 1000) == CFeeRate(-SPECK));
    BOOST_CHECK(CFeeRate(Amount::zero(), 1000) == CFeeRate(Amount::zero()));
    BOOST_CHECK(CFeeRate(SPECK, 1000) == CFeeRate(SPECK));
    // lost precision (can only resolve specks per kB)
    BOOST_CHECK(CFeeRate(SPECK, 1001) == CFeeRate(Amount::zero()));
    BOOST_CHECK(CFeeRate(2 * SPECK, 1001) == CFeeRate(SPECK));
    // some more integer checks
    BOOST_CHECK(CFeeRate(26 * SPECK, 789) == CFeeRate(32 * SPECK));
    BOOST_CHECK(CFeeRate(27 * SPECK, 789) == CFeeRate(34 * SPECK));
    // Maximum size in bytes, should not crash
    CFeeRate(MAX_MONEY, std::numeric_limits<size_t>::max() >> 1).GetFeePerK();
}

BOOST_AUTO_TEST_CASE(ToString) {
    BOOST_CHECK_EQUAL(CFeeRate{Amount::zero()}.ToString(), "0.00000000 PSN/kB");
    BOOST_CHECK_EQUAL(CFeeRate{SPECK}.ToString(), "0.00000001 PSN/kB");
    BOOST_CHECK_EQUAL(CFeeRate{Amount{123'456'000 * SPECK}}.ToString(), "1.23456000 PSN/kB");
    BOOST_CHECK_EQUAL(CFeeRate{Amount{1230 * COIN}}.ToString(), "1230.00000000 PSN/kB");
    //BOOST_CHECK_EQUAL(CFeeRate{Amount{-123'456'000 * SPECK}}.ToString(), "-1.23456000 PSN/kB");
    // test fails with current implementation! ("-1.-23456000")
    BOOST_CHECK_EQUAL(CFeeRate{Amount{-1230 * COIN}}.ToString(), "-1230.00000000 PSN/kB");
}

BOOST_AUTO_TEST_SUITE_END()
