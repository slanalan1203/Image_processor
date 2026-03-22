#include "Filters.h"

GreyFilter::GreyFilter() : Filter() {
}

Color GreyFilter::FilterSpecifier(size_t x, size_t y, Image& image) {
    Color color = image.image_data[x + y * image.width];
    float new_color = GREY_RED * color.red + GREY_GREEN * color.green + GREY_BLUE * color.blue;
    return Color(new_color, new_color, new_color);
}

void GreyFilter::UsingFilter(Image& image) {
    Filter::IterationOnImage(GreyFilter::FilterSpecifier, image);
}