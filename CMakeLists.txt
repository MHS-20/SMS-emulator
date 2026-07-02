cmake_minimum_required(VERSION 3.10)
project(SMSemu VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)

# SDL2 provides SDL2::SDL2 target; find_package handles includes automatically

add_executable(smsemu
    src/main.cpp
    src/types.hpp
    src/bit_utils.hpp
    src/logger.hpp
    src/logger.cpp
    src/game_settings.hpp
    src/game_settings.cpp
    src/z80.hpp
    src/z80.cpp
    src/z80_opcodes.hpp
    src/z80_jump_table.hpp
    src/z80_mnemonics.hpp
    src/z80_ddfd.hpp
    src/tms9918a.hpp
    src/tms9918a.cpp
    src/sn79489.hpp
    src/sn79489.cpp
    src/emulator.hpp
    src/emulator.cpp
    src/master_system.hpp
    src/master_system.cpp
)

target_include_directories(smsemu PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${OPENGL_INCLUDE_DIR}
    src
)

target_link_libraries(smsemu PRIVATE
    SDL2::SDL2
    OpenGL::GL
)

# Needed for SDL2 headers on some systems
if(SDL2_FOUND AND NOT TARGET SDL2::SDL2)
    add_library(SDL2::SDL2 INTERFACE IMPORTED)
    set_target_properties(SDL2::SDL2 PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${SDL2_INCLUDE_DIRS}"
        INTERFACE_LINK_LIBRARIES "${SDL2_LIBRARIES}"
    )
endif()

install(TARGETS smsemu RUNTIME DESTINATION bin)
