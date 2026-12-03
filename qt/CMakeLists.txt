cmake_minimum_required(VERSION 3.22)
project(ClassicLookQt VERSION 1.2.0 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# Header-only. Link it and include <classic_look/classic_qt.h>.
add_library(classic_look_qt INTERFACE)
add_library(classic::qt ALIAS classic_look_qt)
target_include_directories(classic_look_qt INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/classic_look/..)
target_compile_features(classic_look_qt INTERFACE cxx_std_17)
target_link_libraries(classic_look_qt INTERFACE Qt6::Widgets)

if(PROJECT_IS_TOP_LEVEL)
  enable_testing()
  add_executable(classic_core_test tests/classic_core_test.cpp)
  target_include_directories(classic_core_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} tests)
  add_test(NAME core COMMAND classic_core_test)

  add_executable(classic_qt_test tests/qt_test.cpp)
  target_link_libraries(classic_qt_test PRIVATE classic::qt)
  add_test(NAME qt COMMAND classic_qt_test)
  set_tests_properties(qt PROPERTIES ENVIRONMENT QT_QPA_PLATFORM=offscreen)
endif()
