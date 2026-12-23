cmake_minimum_required(VERSION 3.28)
project(CaballeroVsGoblins LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Descarga y compila SFML automáticamente (Mac y Windows)
# No usamos red en este juego, así que no compilamos ese módulo
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(juego
    "src/main.cpp"
    "src/Player.cpp"
    "src/SceneManager.cpp"
    "src/GameScene.cpp"
)
target_include_directories(juego PRIVATE include)
target_compile_features(juego PRIVATE cxx_std_20)
target_link_libraries(juego PRIVATE SFML::Graphics SFML::Audio)

# Copia la carpeta assets junto al ejecutable después de compilar
add_custom_command(TARGET juego POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:juego>/assets)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT juego)
