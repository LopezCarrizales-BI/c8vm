add_executable(test_roms test_roms.c)
target_link_libraries(test_roms PRIVATE chip8_core)

if (MSVC)
    target_compile_options(test_roms PRIVATE /W4)
else ()
    target_compile_options(test_roms PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif ()

add_test(NAME rom_chip8_logo COMMAND test_roms "${CMAKE_CURRENT_SOURCE_DIR}/roms/1-chip8-logo.ch8" 0x2C968A81)
add_test(NAME rom_ibm_logo COMMAND test_roms "${CMAKE_CURRENT_SOURCE_DIR}/roms/2-ibm-logo.ch8" 0xF488FEC5)
add_test(NAME rom_corax COMMAND test_roms "${CMAKE_CURRENT_SOURCE_DIR}/roms/3-corax+.ch8" 0x1A4FAE7E)
add_test(NAME rom_flags COMMAND test_roms "${CMAKE_CURRENT_SOURCE_DIR}/roms/4-flags.ch8" 0xCB36BB7A)
