#include "Filters.h"

Color MatrixFilter::FilterSpecifier(size_t x, size_t y, Image& image, const Matrix& matrix, float param) {
    std::array<float, 3> color = {0., 0., 0.};
    int start_i = static_cast<int>(y) - 1;
    int start_j = static_cast<int>(x) - 1;
    int end_i = static_cast<int>(y) + 2;
    int end_j = static_cast<int>(x) + 2;
    for (int i = start_i; i < end_i; ++i) {
        for (int j = start_j; j < end_j; ++j) {
            int i1 = std::min(static_cast<int>(image.initial_height) - 1, std::max(0, i));
            int j1 = std::min(static_cast<int>(image.initial_width) - 1, std::max(0, j));
            color[0] += image.image_data[i1 * image.initial_width + j1].red * matrix[i - start_i][j - start_j];
            color[1] += image.image_data[i1 * image.initial_width + j1].green * matrix[i - start_i][j - start_j];
            color[2] += image.image_data[i1 * image.initial_width + j1].blue * matrix[i - start_i][j - start_j];
        }
    }
    color[0] = std::min(static_cast<float>(1), std::max(static_cast<float>(0), color[0]));
    color[1] = std::min(static_cast<float>(1), std::max(static_cast<float>(0), color[1]));
    color[2] = std::min(static_cast<float>(1), std::max(static_cast<float>(0), color[2]));
    if (param != -1) {
        if (color[0] > param || color[1] > param || color[2] > param) {
            return Color(1, 1, 1);
        } else {
            return Color(0, 0, 0);
        }
    }
    Color new_color = Color(color[0], color[1], color[2]);
    return new_color;
}

void MatrixFilter::IterationOnImage(
    std::function<Color(size_t width, size_t height, Image& image, Matrix matrix, float param)> filter_specifier,
    Image& image, Matrix matrix, float param) {
    for (size_t i = 0; i < image.initial_height; ++i) {
        for (size_t j = 0; j < image.initial_width; ++j) {
            image.new_image_data.push_back(filter_specifier(j, i, image, matrix, param));
        }
    }
    image.image_data.clear();
    image.image_data = image.new_image_data;
    image.new_image_data.clear();
}