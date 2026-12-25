cmake_minimum_required(VERSION 4.5.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_TOOLCHAIN_FILE "D:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "")

project(Game)

add_executable(game
    main.cpp
    console_utils.cpp
    art.cpp
    game.cpp
    config.cpp
    load.cpp
    draw.cpp
)

if(MSVC)
    target_compile_options(game PRIVATE /utf-8)
endif()

find_package(ICU REQUIRED COMPONENTS uc i18n)

target_link_libraries(game PRIVATE ICU::uc ICU::i18n)

target_compile_definitions(game PRIVATE UNICODE _UNICODE)

set(ART_FILES
    ${CMAKE_SOURCE_DIR}/art3.txt
    ${CMAKE_SOURCE_DIR}/art5.txt
    ${CMAKE_SOURCE_DIR}/art6.txt
    ${CMAKE_SOURCE_DIR}/art7.txt
)

foreach(file ${ART_FILES})
    add_custom_command(
        TARGET game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
                ${file}
                $<TARGET_FILE_DIR:game>/
        COMMENT "Copying art file: ${file}"
    )
endforeach()

