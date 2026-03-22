#include "Filters.h"

void Filter::IterationOnImage(std::function<Color(size_t x, size_t y, Image& image)> filter_specifier, Image& image) {
    for (size_t i = 0; i < image.height; ++i) {
        for (size_t j = 0; j < image.width; ++j) {
            image.image_data[i * image.width + j] = filter_specifier(j, i, image);
        }
    }
}