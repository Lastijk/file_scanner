cmake_minimum_required(VERSION 3.22)
project(kaspersky CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(FETCH_GTEST "Download GoogleTest via FetchContent" OFF)

  add_library(scannerlib SHARED
        src/scanner/Scanner.cpp
        src/scanner/HashDatabase.cpp
        src/scanner/Logger.cpp
        src/scanner/Md5.cpp
        src/scanner/Scanner.h
        src/scanner/HashDatabase.h
        src/scanner/Logger.h
        src/scanner/Md5.h
        src/scanner/export.h
)
target_include_directories(scannerlib PUBLIC src/scanner)
target_compile_definitions(scannerlib PRIVATE SCANNERLIB_EXPORTS)

add_executable(scanner main.cpp)

set_target_properties(scanner PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
        OUTPUT_NAME "scanner"
)

set_target_properties(scannerlib PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
        OUTPUT_NAME "scannerlib"
)

if (WIN32)
  set_target_properties(scanner PROPERTIES SUFFIX ".exe")
  if (MINGW)
    target_link_options(scanner PRIVATE "-Wl,--subsystem,console")
    target_link_options(scanner PRIVATE "-static-libstdc++" "-static-libgcc")
    target_link_options(scannerlib PRIVATE "-static-libstdc++" "-static-libgcc")
    target_link_libraries(scanner PRIVATE -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic)
    target_link_libraries(scannerlib PRIVATE -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic)
    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    set(_DLL_WINPTHREAD "${MINGW_BIN_DIR}/libwinpthread-1.dll")
    set(_DLL_STDCPP    "${MINGW_BIN_DIR}/libstdc++-6.dll")
    set(_DLL_GCCSEH    "${MINGW_BIN_DIR}/libgcc_s_seh-1.dll")
    if (EXISTS "${_DLL_WINPTHREAD}")
      add_custom_command(TARGET scanner POST_BUILD
              COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_DLL_WINPTHREAD}" "$<TARGET_FILE_DIR:scanner>/libwinpthread-1.dll")
      add_custom_command(TARGET scannerlib POST_BUILD
              COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_DLL_WINPTHREAD}" "$<TARGET_FILE_DIR:scannerlib>/libwinpthread-1.dll")
    endif()
    if (EXISTS "${_DLL_STDCPP}")
      add_custom_command(TARGET scanner POST_BUILD
              COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_DLL_STDCPP}" "$<TARGET_FILE_DIR:scanner>/libstdc++-6.dll")
      add_custom_command(TARGET scannerlib POST_BUILD
              COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_DLL_STDCPP}" "$<TARGET_FILE_DIR:scannerlib>/libstdc++-6.dll")
    endif()
    if (EXISTS "${_DLL_GCCSEH}")
      add_custom_command(TARGET scanner POST_BUILD
              COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_DLL_GCCSEH}" "$<TARGET_FILE_DIR:scanner>/libgcc_s_seh-1.dll")
      add_custom_command(TARGET scannerlib POST_BUILD
              COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_DLL_GCCSEH}" "$<TARGET_FILE_DIR:scannerlib>/libgcc_s_seh-1.dll")
    endif()
  elseif (MSVC)
  endif()
endif()

set_target_properties(scanner PROPERTIES WIN32_EXECUTABLE OFF)

target_link_libraries(scanner PRIVATE scannerlib)

include(CTest)
if (BUILD_TESTING)
  enable_testing()
  if (EXISTS ${CMAKE_SOURCE_DIR}/third_party/googletest/CMakeLists.txt)
    add_subdirectory(third_party/googletest)
    set(GTEST_OK TRUE)
  else()
    include(FetchContent)
    FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    set(GTEST_OK TRUE)
  endif()

  if (GTEST_OK)
    add_executable(scanner_tests
            tests/test_hashdb.cpp
            tests/test_md5.cpp
    )
    target_link_libraries(scanner_tests PRIVATE scannerlib GTest::gtest GTest::gtest_main)
    add_test(NAME scanner_tests COMMAND scanner_tests)
  else()
    message(WARNING "GTest not found; tests are disabled.")
  endif()
endif()
