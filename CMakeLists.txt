cmake_minimum_required(VERSION 3.26)
project(BibbleLSP VERSION 0.1.0 LANGUAGES CXX)

include(CMakePackageConfigHelpers)
include(FetchContent)

set(URIPARSER_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(URIPARSER_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(URIPARSER_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(URIPARSER_BUILD_WCHAR_T OFF CACHE BOOL "" FORCE)
set(URIPARSER_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
set(URIPARSER_SHARED_LIBS OFF CACHE BOOL "" FORCE)

include(FetchContent)

FetchContent_Declare(
    uriparser
    GIT_REPOSITORY https://github.com/uriparser/uriparser.git
    GIT_TAG        uriparser-1.0.3
)
FetchContent_MakeAvailable(uriparser)

FetchContent_Declare(BibbleC
    GIT_REPOSITORY https://github.com/JannikBulow/BibbleC
    GIT_TAG master
)
FetchContent_MakeAvailable(BibbleC)


set(SOURCES
    src/analysis.cpp
    src/dispatcher.cpp
    src/document_store.cpp
    src/formatter.cpp
    src/main.cpp
    src/module_index.cpp
    src/semantic_tokens.cpp
    src/server.cpp
    src/transport.cpp
)

set(HEADERS
    include/BibbleLSP/analysis.h
    include/BibbleLSP/dispatcher.h
    include/BibbleLSP/document_store.h
    include/BibbleLSP/formatter.h
    include/BibbleLSP/json.h
    include/BibbleLSP/module_index.h
    include/BibbleLSP/semantic_tokens.h
    include/BibbleLSP/server.h
    include/BibbleLSP/transport.h
    include/BibbleLSP/uri.h
)

source_group(TREE ${PROJECT_SOURCE_DIR} FILES ${SOURCES} ${HEADERS})

add_executable(BibbleLSP ${SOURCES} ${HEADERS})

target_include_directories(BibbleLSP PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>/include
    $<INSTALL_INTERFACE:include>
)

target_compile_features(BibbleLSP PUBLIC cxx_std_20)

target_link_libraries(BibbleLSP PRIVATE BibbleC-framework-static uriparser::uriparser)

set_target_properties(BibbleLSP PROPERTIES OUTPUT_NAME "bibblelsp")

configure_package_config_file(
    cmake/BibbleLSPConfig.in
    ${CMAKE_CURRENT_BINARY_DIR}/BibbleLSPConfig.cmake
    INSTALL_DESTINATION lib/cmake/BibbleLSP
)

write_basic_config_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/BibbleLSPConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(
    TARGETS BibbleLSP
    EXPORT BibbleLSPTargets
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(
    DIRECTORY include/
    DESTINATION include
)

install(
    EXPORT BibbleLSPTargets
    FILE BibbleLSPTargets.cmake
    NAMESPACE Bibble::
    DESTINATION lib/cmake/BibbleLSP
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/BibbleLSPConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/BibbleLSPConfigVersion.cmake
    DESTINATION lib/cmake/BibbleLSP
)