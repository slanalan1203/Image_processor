#include "Image.h"

Image::Image() {
}

Image::Image(size_t width_in, size_t height_in) : width(width_in), height(height_in) {
}

void Image::ReadData(const std::string& path) {
    std::ifstream file_stream;
    file_stream.open(path, std::ios::in | std::ios::binary);
    unsigned char header_file[FILE_HEADER_SIZE];
    unsigned char information_header_file[INFORMATION_HEADER_SIZE];
    file_stream.read(reinterpret_cast<char*>(header_file), FILE_HEADER_SIZE);
    for (int i = 0; i < FILE_HEADER_SIZE; ++i) {
        header_file_str_.push_back(static_cast<char>(header_file[i]));
    }
    file_stream.read(reinterpret_cast<char*>(information_header_file), INFORMATION_HEADER_SIZE);
    for (int i = 0; i < INFORMATION_HEADER_SIZE; ++i) {
        info_header_file_str_.push_back(static_cast<char>(information_header_file[i]));
    }
    if (header_file[0] != 'B' || header_file[1] != 'M') {
        file_stream.close();
        throw Image::WrongTypeOFImage();
    }
    for (int i = WIDTH_START_IN_H; i < WIDTH_END_IN_H; ++i) {
        width += (information_header_file[i] << VECTOR_OF_BITS[i - WIDTH_START_IN_H]);
        height += (information_header_file[WIDTH_START_IN_H + i] << VECTOR_OF_BITS[i - WIDTH_START_IN_H]);
    }
    padding_ = ((4 - (width * 3) % 4) % 4);
    initial_height = height;
    initial_width = width;
    for (size_t i = 0; i < height; ++i) {
        for (size_t j = 0; j < width; ++j) {
            unsigned char color[3];
            file_stream.read(reinterpret_cast<char*>(color), 3);
            image_data.push_back((Color(static_cast<float>(color[2]) / NORM, static_cast<float>(color[1]) / NORM,
                                        static_cast<float>(color[0]) / NORM)));
        }
        file_stream.ignore(static_cast<int64_t>(padding_));
    }
    file_stream.close();
}

void Image::WriteData(const std::string& path) {
    std::ofstream file_stream;
    file_stream.open(path, std::ios::out | std::ios::binary);
    file_stream.write(header_file_str_.c_str(), FILE_HEADER_SIZE);
    file_stream.write(info_header_file_str_.c_str(), INFORMATION_HEADER_SIZE);
    for (size_t i = 0; i < height; ++i) {
        for (size_t j = 0; j < width; ++j) {
            unsigned char color[3];
            size_t new_point = i * initial_width + j + (initial_height - height) * initial_width;
            color[2] = static_cast<unsigned char>(image_data[new_point].red * NORM);
            color[1] = static_cast<unsigned char>(image_data[new_point].green * NORM);
            color[0] = static_cast<unsigned char>(image_data[new_point].blue * NORM);
            file_stream.write(reinterpret_cast<char*>(color), 3);
        }
        if (padding_ != 0) {
            std::vector<unsigned char> pad(padding_, 0);
            file_stream.write(reinterpret_cast<char*>(pad.data()), static_cast<int64_t>(padding_));
        }
    }
    file_stream.close();
}

void Image::Resize() {
    padding_ = ((4 - (width * 3) % 4) % 4);
    int file_size = static_cast<int>(HEADERS_SIZE + width * height * 3 + padding_ * width);
    for (size_t i = WIDTH_START_IN_H; i < WIDTH_END_IN_H; ++i) {
        info_header_file_str_[i] = static_cast<char>(width >> VECTOR_OF_BITS[i - WIDTH_START_IN_H]);
        info_header_file_str_[WIDTH_START_IN_H + i] = static_cast<char>(height >> VECTOR_OF_BITS[i - WIDTH_START_IN_H]);
        header_file_str_[2 + i] = static_cast<char>(file_size >> VECTOR_OF_BITS[i - WIDTH_START_IN_H]);
    }
}

void Image::SetInputPath(std::string input_path) {
    input_path_ = input_path;
}

void Image::SetOutputPath(std::string output_path) {
    output_path_ = output_path;
}

std::string Image::GetInputPath() const {
    return input_path_;
}

std::string Image::GetOutputPath() const {
    return output_path_;
}
