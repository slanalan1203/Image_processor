#include <catch2/catch_test_macros.hpp>

#include "../FilterStorage/FilterStorage.h"

#include <filesystem>

namespace {
const int PARAM_AMOUNT_5 = 5;
const int PARAM_AMOUNT_7 = 7;
const int LENNA_WIDTH = 2048;
const int LENNA_HEIGHT = 2048;
const double EPS = 0.01;

const std::string PROGRAM_NAME = "image_processor";
const std::string SOURCE_DIR = IMAGE_PROCESSOR_SOURCE_DIR;
const std::string TEST_DATA_DIR = SOURCE_DIR + "/test_script/data/";
const std::string GRADIENT_RESULTS_DIR = SOURCE_DIR + "/Gradient_Filter_Results/";

std::string MakeTempBmpPath(const std::string& filename) {
    const std::filesystem::path path = std::filesystem::temp_directory_path() / filename;
    std::filesystem::remove(path);
    return path.string();
}
}  // namespace

TEST_CASE("StorageOfFilters parses basic arguments") {
    StorageOfFilters storage(1);
    Image image;
    std::string program_name = PROGRAM_NAME;
    std::string input_file = "Input_file.bmp";
    std::string output_file = "Output_file";
    std::string filter_name = "-sharp";
    char* temp_array[] = {&program_name[0], &input_file[0], &output_file[0], &filter_name[0]};
    char** argv = temp_array;
    storage.GetInfoFromConsole(4, argv, storage, image);
    REQUIRE(image.GetInputPath() == input_file);
    REQUIRE(image.GetOutputPath() == output_file);
}

TEST_CASE("Image::ReadData reads bmp") {
    StorageOfFilters storage(1);
    Image image;
    std::string program_name = PROGRAM_NAME;
    std::string input_file = TEST_DATA_DIR + "lenna.bmp";
    std::string output_file = "Output_file";
    std::string filter_name = "-sharp";
    char* temp_array[] = {&program_name[0], &input_file[0], &output_file[0], &filter_name[0]};
    char** argv = temp_array;
    storage.GetInfoFromConsole(4, argv, storage, image);
    image.ReadData(image.GetInputPath());
    REQUIRE(image.image_data.size() == LENNA_HEIGHT * LENNA_WIDTH);
    REQUIRE(image.height == LENNA_HEIGHT);
    REQUIRE(image.width == LENNA_WIDTH);
}

TEST_CASE("Image::WriteData writes bmp") {
    const std::string output_path = MakeTempBmpPath("image_processor_write_test.bmp");

    StorageOfFilters storage1(1);
    Image image1;
    std::string program_name1 = PROGRAM_NAME;
    std::string input_file1 = TEST_DATA_DIR + "lenna.bmp";
    std::string output_file1 = output_path;
    char* temp_array1[] = {&program_name1[0], &input_file1[0], &output_file1[0]};
    char** argv1 = temp_array1;
    storage1.GetInfoFromConsole(3, argv1, storage1, image1);
    image1.ReadData(image1.GetInputPath());
    image1.WriteData(image1.GetOutputPath());

    StorageOfFilters storage2(1);
    Image image2;
    std::string program_name2 = PROGRAM_NAME;
    std::string input_file2 = output_path;
    std::string output_file2 = "output_path.bmp";
    char* temp_array2[] = {&program_name2[0], &input_file2[0], &output_file2[0]};
    char** argv2 = temp_array2;
    storage2.GetInfoFromConsole(3, argv2, storage2, image2);
    image2.ReadData(image2.GetInputPath());

    for (size_t i = 0; i < image1.height; ++i) {
        for (size_t j = 0; j < image2.width; ++j) {
            size_t coordinate = i * image1.width + j;
            REQUIRE(image1.image_data[coordinate].red == image2.image_data[coordinate].red);
            REQUIRE(image1.image_data[coordinate].green == image2.image_data[coordinate].green);
            REQUIRE(image1.image_data[coordinate].blue == image2.image_data[coordinate].blue);
        }
    }

    std::filesystem::remove(output_path);
}

TEST_CASE("Unknown filter throws exception") {
    StorageOfFilters storage(1);
    Image image;
    std::string program_name = PROGRAM_NAME;
    std::string input_file = "Input_file.bmp";
    std::string output_file = "Output_file";
    std::string wrong_filter_name = "-shrp";
    char* temp_array[] = {&program_name[0], &input_file[0], &output_file[0], &wrong_filter_name[0]};
    char** argv = temp_array;
    try {
        storage.GetInfoFromConsole(4, argv, storage, image);
    } catch (const std::exception&) {
        return;
    }
    FAIL("Expected exception throw");
}

TEST_CASE("Wrong filter parameter throws exception") {
    StorageOfFilters storage(1);
    Image image;
    std::string program_name = PROGRAM_NAME;
    std::string input_file = "Input_file.bmp";
    std::string output_file = "Output_file";
    std::string filter_name = "-blur";
    std::string parameter = "lol";
    char* temp_array[] = {&program_name[0], &input_file[0], &output_file[0], &filter_name[0], &parameter[0]};
    char** argv = temp_array;
    try {
        storage.GetInfoFromConsole(PARAM_AMOUNT_5, argv, storage, image);
    } catch (const std::exception&) {
        return;
    }
    FAIL("Expected exception throw");
}

TEST_CASE("Wrong input file extension throws exception") {
    StorageOfFilters storage(1);
    Image image;
    std::string program_name = PROGRAM_NAME;
    std::string input_file = "Input_file.bpm";
    std::string output_file = "Output_file";
    std::string filter_name = "-blur";
    std::string parameter = "0.5";
    char* temp_array[] = {&program_name[0], &input_file[0], &output_file[0], &filter_name[0], &parameter[0]};
    char** argv = temp_array;
    try {
        storage.GetInfoFromConsole(4, argv, storage, image);
    } catch (const std::exception&) {
        return;
    }
    FAIL("Expected exception throw");
}

TEST_CASE("Gradient filter output matches expected image") {
    const std::string output_path = MakeTempBmpPath("image_processor_gradient_test.bmp");

    StorageOfFilters storage1(1);
    Image image1;
    std::string program_name1 = PROGRAM_NAME;
    std::string input_file1 = TEST_DATA_DIR + "lenna.bmp";
    std::string output_file1 = output_path;
    std::string filter_name = "-gradient";
    std::string param1 = "vertical";
    std::string param2 = "linear";
    std::string param3 = "inv";
    char* temp_array1[] = {&program_name1[0], &input_file1[0], &output_file1[0], &filter_name[0],
                           &param1[0],        &param2[0],      &param3[0]};
    char** argv1 = temp_array1;
    storage1.GetInfoFromConsole(PARAM_AMOUNT_7, argv1, storage1, image1);
    image1.ReadData(image1.GetInputPath());
    storage1.UseFilters(image1);
    image1.WriteData(image1.GetOutputPath());

    StorageOfFilters storage2(1);
    Image image2;
    std::string program_name2 = PROGRAM_NAME;
    std::string input_file2 = GRADIENT_RESULTS_DIR + "vertical_linear_inv.bmp";
    std::string output_file2 = "output_path.bmp";
    char* temp_array2[] = {&program_name2[0], &input_file2[0], &output_file2[0]};
    char** argv2 = temp_array2;
    storage2.GetInfoFromConsole(3, argv2, storage2, image2);
    image2.ReadData(image2.GetInputPath());

    for (size_t i = 0; i < image1.height; ++i) {
        for (size_t j = 0; j < image2.width; ++j) {
            size_t coordinate = i * image1.width + j;
            REQUIRE(std::abs(image1.image_data[coordinate].red - image2.image_data[coordinate].red) < EPS);
            REQUIRE(std::abs(image1.image_data[coordinate].green - image2.image_data[coordinate].green) < EPS);
            REQUIRE(std::abs(image1.image_data[coordinate].blue - image2.image_data[coordinate].blue) < EPS);
        }
    }

    std::filesystem::remove(output_path);
}

TEST_CASE("Gradient filter validates parameters") {
    StorageOfFilters storage1(1);
    Image image1;
    std::string program_name1 = PROGRAM_NAME;
    std::string input_file1 = TEST_DATA_DIR + "lenna.bmp";
    std::string output_file1 = "output_file.bmp";
    std::string filter_name = "-gradient";
    std::string param1 = "ertical";
    std::string param2 = "linear";
    std::string param3 = "inv";
    char* temp_array1[] = {&program_name1[0], &input_file1[0], &output_file1[0], &filter_name[0],
                           &param1[0],        &param2[0],      &param3[0]};
    char** argv1 = temp_array1;
    try {
        storage1.GetInfoFromConsole(PARAM_AMOUNT_7, argv1, storage1, image1);
    } catch (const std::exception&) {
        return;
    }
    FAIL("Expected exception throw");
}
