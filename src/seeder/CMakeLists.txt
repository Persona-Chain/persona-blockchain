# Copyright (c) 2025-2026 The Hatch developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.

project(hatch-seeder)

add_library(seeder hatch.cpp db.cpp dns.cpp util.cpp)
target_link_libraries(seeder common hatchconsensus)

add_executable(hatch-seeder main.cpp)
target_link_libraries(hatch-seeder common hatchconsensus seeder)

include(BinaryTest)
add_to_symbols_check(hatch-seeder)
add_to_security_check(hatch-seeder)

include(InstallationHelper)
install_target(hatch-seeder)

if(ENABLE_TEST)
    add_subdirectory(test)
endif()
