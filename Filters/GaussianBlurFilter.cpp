#include "Filters.h"

GaussianBlurFilter::GaussianBlurFilter(float sigma) {
    radius_sigma_ = sigma;
}

std::vector<int> GaussianBlurFilter::BoxesForGauss(float sigma, double number) {
    double width_ideal = sqrt((NORMING * sigma * sigma / (number) + 1));
    int width_lower = floor(width_ideal);
    if (width_lower % 2 == 0) {
        --width_lower;
    }
    int width_upper = width_lower + 2;
    double m_ideal =
        (NORMING * sigma * sigma - number * width_lower * width_lower - 4 * number * width_lower - 3 * number) /
        (-4 * width_lower - 4);
    double m = round(m_ideal);
    std::vector<int> sizes;
    for (int i = 0; i < number; ++i) {
        sizes.push_back(i < m ? width_lower : width_upper);
    }
    return sizes;
}

void GaussianBlurFilter::BoxBlur(std::vector<Color>& source, std::vector<Color>& target, size_t width, size_t height,
                                 float sigma) {
    for (int i = 0; i < static_cast<int>(source.size()); ++i) {
        target[i] = source[i];
    }
    BoxBlurH(target, source, width, height, sigma);
    BoxBlurT(source, target, width, height, sigma);
}

void GaussianBlurFilter::BoxBlurH(std::vector<Color>& source, std::vector<Color>& target, size_t width, size_t height,
                                  float sigma) {
    for (int i = 0; i < static_cast<int>(height); ++i) {
        for (int j = 0; j < static_cast<int>(width); ++j) {
            float new_red = 0;
            float new_green = 0;
            float new_blue = 0;
            for (int x = static_cast<int>(static_cast<float>(j) - sigma);
                 x < static_cast<int>(static_cast<float>(j) + sigma + 1); ++x) {
                int x1 = std::min(static_cast<int>(width) - 1, std::max(0, x));
                new_red += source[i * width + x1].red;
                new_green += source[i * width + x1].green;
                new_blue += source[i * width + x1].blue;
            }
            target[i * width + j] =
                Color(new_red / (2 * sigma + 1), new_green / (2 * sigma + 1), new_blue / (2 * sigma + 1));
        }
    }
}

void GaussianBlurFilter::BoxBlurT(std::vector<Color>& source, std::vector<Color>& target, size_t width, size_t height,
                                  float sigma) {
    for (int i = 0; i < static_cast<int>(height); ++i) {
        for (int j = 0; j < static_cast<int>(width); ++j) {
            float new_red = 0;
            float new_green = 0;
            float new_blue = 0;
            for (int y = static_cast<int>(static_cast<float>(i) - sigma);
                 y < static_cast<int>(static_cast<float>(i) + sigma + 1); ++y) {
                int y1 = std::min(static_cast<int>(height) - 1, std::max(0, y));
                new_red += source[y1 * width + j].red;
                new_green += source[y1 * width + j].green;
                new_blue += source[y1 * width + j].blue;
            }
            target[i * width + j] =
                Color(new_red / (2 * sigma + 1), new_green / (2 * sigma + 1), new_blue / (2 * sigma + 1));
        }
    }
}

void GaussianBlurFilter::UsingFilter(Image& image) {
    for (int i = 0; i < static_cast<int>(image.width * image.height); ++i) {
        image.new_image_data.push_back(Color());
    }
    std::vector<int> boxes = GaussianBlurFilter::BoxesForGauss(radius_sigma_, 3);
    BoxBlur(image.image_data, image.new_image_data, image.width, image.height, static_cast<float>((boxes[0] - 1) / 2));
    BoxBlur(image.new_image_data, image.image_data, image.width, image.height, static_cast<float>((boxes[1] - 1) / 2));
    BoxBlur(image.image_data, image.new_image_data, image.width, image.height, static_cast<float>((boxes[2] - 1) / 2));
    image.image_data.clear();
    image.image_data = image.new_image_data;
    image.new_image_data.clear();
}