cmake_minimum_required(VERSION 3.16)
project(image_processor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
option(IMAGE_PROCESSOR_BUILD_TESTS "Build C++ unit tests" OFF)

set(IMAGE_PROCESSOR_SOURCES
    Color/Color.cpp
    Filters/CropFilter.cpp
    Filters/EdgeFilter.cpp
    Filters/Filter.cpp
    Filters/GaussianBlurFilter.cpp
    Filters/GradientFilter.cpp
    Filters/GreyFilter.cpp
    Filters/MatrixFilter.cpp
    Filters/NegativeFilter.cpp
    Filters/SharpeningFilter.cpp
    FilterStorage/FilterStorage.cpp
    Image/Image.cpp
)

add_executable(image_processor
    ${IMAGE_PROCESSOR_SOURCES}
    image_processor.cpp
)

if(IMAGE_PROCESSOR_BUILD_TESTS)
    include(CTest)
    include(FetchContent)

    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.4
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(image_processor_tests
        Tests/Test.cpp
        ${IMAGE_PROCESSOR_SOURCES}
    )
    target_link_libraries(image_processor_tests PRIVATE Catch2::Catch2WithMain)
    target_include_directories(image_processor_tests PRIVATE .)
    target_compile_definitions(image_processor_tests PRIVATE IMAGE_PROCESSOR_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

    add_test(NAME image_processor_tests COMMAND image_processor_tests)
endif()
