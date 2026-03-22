#pragma once

#include "../Libraries/CommonLibraries.h"

const float GREY_RED = 0.299;
const float GREY_GREEN = 0.587;
const float GREY_BLUE = 0.114;

class Color {
public:
    Color();
    Color(float red_input, float green_input, float blue_input);
    const void Print() const;
    float red;
    float green;
    float blue;
    bool operator==(const Color& color);
};