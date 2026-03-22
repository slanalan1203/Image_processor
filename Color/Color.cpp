#include "Color.h"

Color::Color() : red(0), green(0), blue(0) {
}

Color::Color(float red_in, float green_in, float blue_in) : red(red_in), green(green_in), blue(blue_in) {
}

const void Color::Print() const {
    std::cout << red << " " << green << " " << blue << std::endl;
}

bool Color::operator==(const Color& color) {
    return std::tie(this->red, this->green, this->blue) == std::tie(color.red, color.green, color.blue);
}
