# Copyright (c) 2018-2024 The Hatch developers

project(test_hatch-qt)

include(TestSuite)
create_test_suite(hatch-qt)
add_dependencies(check check-hatch-qt)

add_test_to_suite(hatch-qt test_hatch-qt
	apptests.cpp
	hatchaddressvalidatortests.cpp
	compattests.cpp
	guiutiltests.cpp
	rpcnestedtests.cpp
	test_main.cpp
	uritests.cpp
	util.cpp

	# Test framework
	../../test/setup_common.cpp
)

target_link_libraries(test_hatch-qt hatch-qt-base Qt5::Test)

# Wallet
if(BUILD_HATCH_WALLET)
	# Add wallet functionality to test_hatch-qt
	target_sources(test_hatch-qt
		PRIVATE
			addressbooktests.cpp
			wallettests.cpp
			../../wallet/test/wallet_test_fixture.cpp
	)

	target_link_libraries(test_hatch-qt wallet)
endif()
