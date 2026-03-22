#include "Filters.h"

NegativeFilter::NegativeFilter() : Filter() {
}

Color NegativeFilter::FilterSpecifier(size_t x, size_t y, Image& image) {
    Color color = image.image_data[x + image.width * y];
    return Color(1 - color.red, 1 - color.green, 1 - color.blue);
}

void NegativeFilter::UsingFilter(Image& image) {
    Filter::IterationOnImage(NegativeFilter::FilterSpecifier, image);
}