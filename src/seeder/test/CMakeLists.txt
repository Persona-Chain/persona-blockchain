# Copyright (c) 2019 The Hatch developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.

project(hatch-seeder-test)

include(TestSuite)
create_test_suite(hatch-seeder)
add_dependencies(check check-hatch-seeder)

add_boost_unit_tests_to_suite(hatch-seeder test_hatch-seeder
	# TODO: make a test library
	../../test/setup_common.cpp

	TESTS
		p2p_messaging_tests.cpp
		parse_name_tests.cpp
		write_name_tests.cpp
)

target_link_libraries(test_hatch-seeder
	common
	hatchconsensus
	seeder
	server
)
