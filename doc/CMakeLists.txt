# Copyright (c) 2019-2021 The Hatch developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.

configure_file(Doxyfile.cmake.in Doxyfile ESCAPE_QUOTES)

option(DOC_ONLINE "Adapt Markdown/HTML documentation for online publication" OFF)
configure_file(
	../cmake/utils/gen-doc-md.sh.in
	gen-doc-md.sh
	@ONLY
)
add_custom_target(doc-md
	COMMENT "Building Markdown documentation..."
	DEPENDS hatchd
	DEPENDS hatch-qt
	DEPENDS hatch-cli
	DEPENDS hatch-tx
	DEPENDS hatch-seeder
	DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/gen-doc-md.sh"
	COMMAND "${CMAKE_CURRENT_BINARY_DIR}/gen-doc-md.sh"
)
add_custom_target(doc-html
	COMMENT "Building HTML documentation..."
	DEPENDS doc-md
	WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
	COMMAND mkdocs build
)

option(ENABLE_MAN "Enable manpages" ON)
if(ENABLE_MAN AND BUILD_HATCH_DAEMON)

	# help2man is required by the `gen-doc-man.sh` script.
	find_program(HELP2MAN "help2man")
	if(NOT HELP2MAN)
		message(
			FATAL_ERROR
			"Failed to find the program 'help2man' required for building manpages. "
			"Please make sure that it is installed and reachable through the system PATH. "
			"To disable manpages, add cmake build option '-DENABLE_MAN=OFF'."
		)
	endif()

	configure_file(
		../cmake/utils/gen-doc-man-footer.sh.in
		man/gen-doc-man-footer.sh
		@ONLY
	)
	add_custom_command(
		OUTPUT man/footer.h2m
		DEPENDS hatchd
		DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/man/gen-doc-man-footer.sh"
		WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/man"
		COMMAND ./gen-doc-man-footer.sh
	)
	configure_file(
		../cmake/utils/gen-doc-man.sh.in
		man/gen-doc-man.sh
		@ONLY
	)
	include(GNUInstallDirs)
	set(MAN_DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")
	add_custom_command(
		OUTPUT man/hatchd.1
		DEPENDS hatchd
		DEPENDS man/footer.h2m
		DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/man/gen-doc-man.sh"
		WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/man"
		COMMAND ./gen-doc-man.sh hatchd
	)
	add_custom_target(doc-man-hatchd
		ALL
		DEPENDS man/hatchd.1
	)
	install(
		FILES "${CMAKE_CURRENT_BINARY_DIR}/man/hatchd.1"
		DESTINATION "${MAN_DESTINATION}"
		COMPONENT hatchd
	)
	if(BUILD_HATCH_QT)
		add_custom_command(
			OUTPUT man/hatch-qt.1
			DEPENDS hatch-qt
			DEPENDS man/footer.h2m
			DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/man/gen-doc-man.sh"
			WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/man"
			COMMAND ./gen-doc-man.sh qt/hatch-qt
		)
		add_custom_target(doc-man-hatch-qt
			ALL
			DEPENDS man/hatch-qt.1
		)
		install(
			FILES "${CMAKE_CURRENT_BINARY_DIR}/man/hatch-qt.1"
			DESTINATION "${MAN_DESTINATION}"
			COMPONENT hatch-qt
		)
	endif()
	if(BUILD_HATCH_CLI)
		add_custom_command(
			OUTPUT man/hatch-cli.1
			DEPENDS hatch-cli
			DEPENDS man/footer.h2m
			DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/man/gen-doc-man.sh"
			WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/man"
			COMMAND ./gen-doc-man.sh hatch-cli
		)
		add_custom_target(doc-man-hatch-cli
			ALL
			DEPENDS man/hatch-cli.1
		)
		install(
			FILES "${CMAKE_CURRENT_BINARY_DIR}/man/hatch-cli.1"
			DESTINATION "${MAN_DESTINATION}"
			COMPONENT hatchd
		)
	endif()
	if(BUILD_HATCH_TX)
		add_custom_command(
			OUTPUT man/hatch-tx.1
			DEPENDS hatch-tx
			DEPENDS man/footer.h2m
			DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/man/gen-doc-man.sh"
			WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/man"
			COMMAND ./gen-doc-man.sh hatch-tx
		)
		add_custom_target(doc-man-hatch-tx
			ALL
			DEPENDS man/hatch-tx.1
		)
		install(
			FILES "${CMAKE_CURRENT_BINARY_DIR}/man/hatch-tx.1"
			DESTINATION "${MAN_DESTINATION}"
			COMPONENT hatchd
		)
	endif()
	if(BUILD_HATCH_SEEDER)
		add_custom_command(
			OUTPUT man/hatch-seeder.1
			DEPENDS hatch-seeder
			DEPENDS man/footer.h2m
			DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/man/gen-doc-man.sh"
			WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/man"
			COMMAND ./gen-doc-man.sh seeder/hatch-seeder
		)
		add_custom_target(doc-man-hatch-seeder
			ALL
			DEPENDS man/hatch-seeder.1)
		install(
			FILES "${CMAKE_CURRENT_BINARY_DIR}/man/hatch-seeder.1"
			DESTINATION "${MAN_DESTINATION}"
			COMPONENT hatch-seeder
		)
	endif()
	add_custom_target(doc-man
		DEPENDS doc-man-hatchd
		DEPENDS doc-man-hatch-qt
		DEPENDS doc-man-hatch-cli
		DEPENDS doc-man-hatch-tx
		DEPENDS doc-man-hatch-seeder
	)
endif()

