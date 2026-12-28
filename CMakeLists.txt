#   CMakeLists.txt
#
#   Author: Paul Hamilton (paul@visualops.com)
#   Date: 7-Nov-2025
#
#   Input file for building dict.
#
#   Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
#   
#   https://github.com/visualopsholdings/dict

cmake_minimum_required(VERSION 3.5)

# we might supoort YAML, but it isn/t linking properly on the pi4.
# works fine on the mac though but right now I don't want to kill
# my build for the mac.
if (APPLE AND NOT IOS)
#  set(USE_YAML ON)
endif ()
# should work but some work to do.
# set (USE_BSON ON)

if (NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
      CACHE STRING "vcpkg toolchain file")
endif ()
if (NOT DEFINED VCPKG_INSTALLED_DIR AND DEFINED ENV{VCPKG_ROOT})
  set(VCPKG_INSTALLED_DIR "/vcpkg-shared-installed"
      CACHE STRING "vcpkg install dir")
endif ()

cmake_policy(SET CMP0167 NEW) # Boost

project (dict)
if (WIN32)
  find_package(reflectcpp CONFIG REQUIRED)
endif ()
if(IOS)
  find_package(Boost 1.90.0 COMPONENTS log REQUIRED)
else()
  find_package(Boost 1.90.0 COMPONENTS unit_test_framework log REQUIRED)
  add_definitions(-DBOOST_ALL_DYN_LINK)
  enable_testing()
endif()
if (USE_YAML)
  find_package(yaml-cpp CONFIG REQUIRED)
endif ()
if (USE_BSON)
  find_package(bsoncxx REQUIRED)
endif ()

if(PROJECT_IS_TOP_LEVEL AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

if (NOT WIN32)
  include_directories(/usr/local/include)
endif()

if (USE_YAML)
  add_compile_definitions(USE_YAML)
  if (APPLE)
    set(YAML_LIB yaml-cpp::yaml-cpp)
  else ()
    set(YAML_LIB yaml-cpp)
  endif ()
endif ()

if (WIN32)
  set(REFLECT_LIB reflectcpp::reflectcpp)
else ()
  set(REFLECT_LIB reflectcpp)
endif ()

if (USE_BSON)
  add_compile_definitions(USE_BSON)
  include_directories(${LIBBSONCXX_INCLUDE_DIR})
  if (WIN32)
    set(BSON_LIBS mongo::bsoncxx_shared)
  else ()
    set(BSON_LIBS mongo::bsoncxx_shared bson2)
  endif ()
endif ()

# fetch from other repos.

include(FetchContent)

FetchContent_Declare(
  dates
  GIT_REPOSITORY https://github.com/visualopsholdings/dates.git
  GIT_TAG main
)
FetchContent_MakeAvailable(dates)

include_directories(${dates_SOURCE_DIR}/include)

add_library(DictLib STATIC     
    src/dict.cpp
    src/dictptr.cpp
    src/dictresult.cpp
  )
  target_link_libraries(DictLib DatesLib ${REFLECT_LIB} ${YAML_LIB} ${BSON_LIBS} ${Boost_LOG_LIBRARY})

if(NOT IOS)

add_executable(DictTest test/dicttest.cpp)
  target_link_libraries(DictTest DictLib DatesLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(DictTest DictTest)

add_executable(ConceptTest test/concepttest.cpp)
  target_link_libraries(ConceptTest DictLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(ConceptTest ConceptTest)

add_executable(PtrTest test/ptrtest.cpp)
  target_link_libraries(PtrTest DictLib DatesLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(PtrTest PtrTest)

add_executable(MonadTest test/monadtest.cpp)
  target_link_libraries(MonadTest DictLib DatesLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(MonadTest MonadTest)

add_executable(ExpectTest test/expecttest.cpp)
  target_link_libraries(ExpectTest DictLib DatesLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(ExpectTest ExpectTest)

add_executable(IncludeTest test/includetest.cpp)
  target_link_libraries(IncludeTest DictLib DatesLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(IncludeTest IncludeTest)

add_executable(DiffTest test/difftest.cpp)
  target_link_libraries(DiffTest DictLib DatesLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(DiffTest DiffTest)

add_executable(FlattenTest test/flattentest.cpp)
  target_link_libraries(FlattenTest DictLib DatesLib ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY})

add_test(FlattenTest FlattenTest)

endif()

