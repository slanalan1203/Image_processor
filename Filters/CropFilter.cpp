#include "Filters.h"

CropFilter::CropFilter(size_t new_width, size_t new_height) : new_width_(new_width), new_height_(new_height) {
}

void CropFilter::UsingFilter(Image& image) {
    if (new_width_ < image.width) {
        image.width = new_width_;
    }
    if (new_height_ < image.height) {
        image.height = new_height_;
    }
    image.Resize();
}