#pragma once

#include "../Libraries/CommonLibraries.h"
#include "../Color/Color.h"

const int FILE_HEADER_SIZE = 14;
const int INFORMATION_HEADER_SIZE = 40;
const int WIDTH_START_IN_H = 4;
const int WIDTH_END_IN_H = 8;
const int HEIGHT_END_IN_H = 12;
const int INT_BASE = 10;
const int HEADERS_SIZE = 54;
const float NORM = 255.0;
const std::vector<int> VECTOR_OF_BITS = {0, 8, 16, 24};

class Image {
public:
    class WrongTypeOFImage : std::exception {};
    Image();
    Image(size_t width, size_t height);
    void ReadData(const std::string& path);
    void WriteData(const std::string& path);
    void Resize();
    void SetInputPath(std::string input_path);
    void SetOutputPath(std::string output_path);
    std::string GetInputPath() const;
    std::string GetOutputPath() const;
    size_t width = 0;
    size_t height = 0;
    size_t initial_width = 0;
    size_t initial_height = 0;
    std::vector<Color> image_data;
    std::vector<Color> new_image_data;

private:
    size_t padding_ = 0;
    std::string input_path_;
    std::string output_path_;
    std::string header_file_str_;
    std::string info_header_file_str_;
};