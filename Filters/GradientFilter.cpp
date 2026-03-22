#include "Filters.h"

GradientFilter::GradientFilter(std::string param, std::string func, std::string inv) {
    if (param == "horizontal") {
        parameter_direction_ = GradientDirections::Horizontal;
    } else if (param == "vertical") {
        parameter_direction_ = GradientDirections::Vertical;
    } else if (param == "central") {
        parameter_direction_ = GradientDirections::Central;
    } else if (param == "diagonal_main") {
        parameter_direction_ = GradientDirections::MainDiagonal;
    } else if (param == "diagonal_side") {
        parameter_direction_ = GradientDirections::SideDiagonal;
    } else {
        throw Filter::WrongParametersException();
    }
    if (func == "linear") {
        parameter_function_ = GradientFunctions::Linear;
    } else if (func == "exp") {
        parameter_function_ = GradientFunctions::Exponential;
    } else if (func == "parabolic") {
        parameter_function_ = GradientFunctions::Parabolic;
    } else {
        throw Filter::WrongParametersException();
    }
    if (inv == "inv") {
        parameter_inv_ = true;
    } else if (inv == "not_inv") {
        parameter_inv_ = false;
    } else {
        throw Filter::WrongParametersException();
    }
}

void GradientFilter::Horizontal(Function filter_specifier, Image &image) const {
    for (size_t i = 0; i < image.height; ++i) {
        for (size_t j = 0; j < image.width; ++j) {
            size_t point = i * image.width + j;
            image.image_data[point] = filter_specifier(j, i, 0, i, static_cast<int>(parameter_inv_), image);
        }
    }
}

void GradientFilter::Vertical(Function filter_specifier, Image &image) const {
    for (size_t i = 0; i < image.height; ++i) {
        for (size_t j = 0; j < image.width; ++j) {
            size_t point = i * image.width + j;
            image.image_data[point] = filter_specifier(j, i, j, 0, static_cast<int>(parameter_inv_), image);
        }
    }
}

void GradientFilter::Central(Function filter_specifier, Image &image) const {
    for (size_t i = 0; i < image.height; ++i) {
        for (size_t j = 0; j < image.width; ++j) {
            size_t point = i * image.width + j;
            image.image_data[point] = filter_specifier(j, i, (image.width + 1) / 2, (image.height + 1) / 2,
                                                       static_cast<int>(parameter_inv_), image);
        }
    }
}

void GradientFilter::DiagonalMain(Function filter_specifier, Image &image) const {
    for (size_t i = 0; i < image.height; ++i) {
        for (size_t j = 0; j < image.width; ++j) {
            size_t point = i * image.width + j;
            image.image_data[point] = filter_specifier(j, i, image.width, 0, static_cast<int>(parameter_inv_), image);
        }
    }
}

void GradientFilter::DiagonalSide(Function filter_specifier, Image &image) const {
    for (size_t i = 0; i < image.height; ++i) {
        for (size_t j = 0; j < image.width; ++j) {
            size_t point = i * image.width + j;
            image.image_data[point] = filter_specifier(j, i, 0, 0, static_cast<int>(parameter_inv_), image);
        }
    }
}

Color GradientFilter::LinearFilterSpecifier(size_t width, size_t height, size_t start_w, size_t start_h, int inv,
                                            Image &image) {
    Color new_color;
    double max_range = sqrt(static_cast<double>((image.width - start_w) * (image.width - start_w) +
                                                (image.height - start_h) * (image.height - start_h)));
    double cur_range =
        sqrt(static_cast<double>((width - start_w) * (width - start_w) + (height - start_h) * (height - start_h)));
    new_color.red =
        std::abs(static_cast<float>(inv - cur_range / max_range)) * image.image_data[height * image.width + width].red;
    new_color.green = std::abs(static_cast<float>(inv - cur_range / max_range)) *
                      image.image_data[height * image.width + width].green;
    new_color.blue =
        std::abs(static_cast<float>(inv - cur_range / max_range)) * image.image_data[height * image.width + width].blue;
    return new_color;
}

Color GradientFilter::ExponentialFilterSpecifier(size_t width, size_t height, size_t start_w, size_t start_h, int inv,
                                                 Image &image) {
    Color new_color;
    double max_range = sqrt(static_cast<double>((image.width - start_w) * (image.width - start_w) +
                                                (image.height - start_h) * (image.height - start_h)));
    double cur_range =
        sqrt(static_cast<double>((width - start_w) * (width - start_w) + (height - start_h) * (height - start_h)));
    new_color.red = std::exp(-std::abs(static_cast<float>(inv - cur_range / max_range))) *
                    image.image_data[height * image.width + width].red;
    new_color.green = std::exp(-std::abs(static_cast<float>(inv - cur_range / max_range))) *
                      image.image_data[height * image.width + width].green;
    new_color.blue = std::exp(-std::abs(static_cast<float>(inv - cur_range / max_range))) *
                     image.image_data[height * image.width + width].blue;
    return new_color;
}

Color GradientFilter::ParabolicFilterSpecifier(size_t width, size_t height, size_t start_w, size_t start_h, int inv,
                                               Image &image) {
    Color new_color;
    double max_range = sqrt(static_cast<double>((image.width - start_w) * (image.width - start_w) +
                                                (image.height - start_h) * (image.height - start_h)));
    double cur_range =
        sqrt(static_cast<double>((width - start_w) * (width - start_w) + (height - start_h) * (height - start_h)));
    new_color.red = static_cast<float>(std::pow(std::abs(static_cast<float>(inv - cur_range / max_range)), 2)) *
                    image.image_data[height * image.width + width].red;
    new_color.green = static_cast<float>(std::pow(std::abs(static_cast<float>(inv - cur_range / max_range)), 2)) *
                      image.image_data[height * image.width + width].green;
    new_color.blue = static_cast<float>(std::pow(std::abs(static_cast<float>(inv - cur_range / max_range)), 2)) *
                     image.image_data[height * image.width + width].blue;
    return new_color;
}

void GradientFilter::UsingFilter(Image &image) {
    Color (*function)(size_t, size_t, size_t, size_t, int, Image &){nullptr};
    switch (parameter_function_) {
        case GradientFunctions::Linear: {
            Color (*function1)(size_t, size_t, size_t, size_t, int, Image &){GradientFilter::LinearFilterSpecifier};
            function = function1;
            break;
        }
        case GradientFunctions::Exponential: {
            Color (*function2)(size_t, size_t, size_t, size_t, int,
                               Image &){GradientFilter::ExponentialFilterSpecifier};
            function = function2;
            break;
        }
        case GradientFunctions::Parabolic: {
            Color (*function3)(size_t, size_t, size_t, size_t, int, Image &){GradientFilter::ParabolicFilterSpecifier};
            function = function3;
            break;
        }
    }
    switch (parameter_direction_) {
        case GradientDirections::Horizontal:
            GradientFilter::Horizontal(function, image);
            break;
        case GradientDirections::Vertical:
            GradientFilter::Vertical(function, image);
            break;
        case GradientDirections::Central:
            GradientFilter::Central(function, image);
            break;
        case GradientDirections::MainDiagonal:
            GradientFilter::DiagonalMain(function, image);
            break;
        case GradientDirections::SideDiagonal:
            GradientFilter::DiagonalSide(function, image);
            break;
    }
}
