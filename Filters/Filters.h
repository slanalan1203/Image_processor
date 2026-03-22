#pragma once

#include "../Libraries/CommonLibraries.h"
#include "../Color/Color.h"
#include "../Image/Image.h"

const int NORMING = 12;

using Matrix = std::array<std::array<float, 3>, 3>;

enum Filters {
    Grey,
    Negative,
    Crop,
    Sharpening,
    Edge,
    Gauss,
};

enum GradientDirections {
    Horizontal,
    Vertical,
    Central,
    MainDiagonal,
    SideDiagonal,
};

enum GradientFunctions {
    Linear,
    Exponential,
    Parabolic,
};

class Filter {
public:
    class WrongParametersException : public std::exception {};
    Filter() = default;
    virtual void UsingFilter(Image& image) = 0;
    virtual ~Filter() = default;

protected:
    static void IterationOnImage(std::function<Color(size_t width, size_t height, Image& image)> filter_specifier,
                                 Image& image);
};

class MatrixFilter : public Filter {
public:
    static const Matrix MATRIX;

protected:
    static void IterationOnImage(
        std::function<Color(size_t width, size_t height, Image& image, Matrix matrix, float param)> filter_specifier,
        Image& image, Matrix matrix, float param);
    static Color FilterSpecifier(size_t x, size_t y, Image& image, const Matrix& matrix, float param);
};

class NegativeFilter : public Filter {
public:
    NegativeFilter();
    void UsingFilter(Image& image) final;

private:
    static Color FilterSpecifier(size_t x, size_t y, Image& image);
};

class GreyFilter : public Filter {
public:
    GreyFilter();
    void UsingFilter(Image& image) final;

private:
    static Color FilterSpecifier(size_t x, size_t y, Image& image);
};

class CropFilter : public Filter {
public:
    CropFilter() = default;
    CropFilter(size_t width, size_t height);
    void UsingFilter(Image& image) final;

private:
    size_t new_width_ = 0;
    size_t new_height_ = 0;
};

class SharpeningFilter : public MatrixFilter {
public:
    SharpeningFilter() = default;
    void UsingFilter(Image& image) final;

private:
    static constexpr Matrix SharpeningMatrix{{{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}}};
};

class EdgeThresholdFilter : public MatrixFilter {
public:
    EdgeThresholdFilter() = default;
    explicit EdgeThresholdFilter(float threshold);
    void UsingFilter(Image& image) final;

private:
    static constexpr Matrix EdgeMatrix{{{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}}};
    float threshold_param_ = 0;
};

class GaussianBlurFilter : public Filter {
public:
    GaussianBlurFilter() = default;
    explicit GaussianBlurFilter(float sigma);
    void UsingFilter(Image& image) final;

private:
    std::vector<int> BoxesForGauss(float sigma, double number);
    void BoxBlur(std::vector<Color>& source, std::vector<Color>& target, size_t width, size_t height, float sigma);
    void BoxBlurH(std::vector<Color>& source, std::vector<Color>& target, size_t width, size_t height, float sigma);
    void BoxBlurT(std::vector<Color>& source, std::vector<Color>& target, size_t width, size_t height, float sigma);
    float radius_sigma_ = 0;
};

class GradientFilter : public Filter {
public:
    GradientFilter() = default;
    GradientFilter(std::string param, std::string func, std::string inv);
    void UsingFilter(Image& image) final;

private:
    using Function =
        std::function<Color(size_t width, size_t height, size_t start_w, size_t start_h, int inv, Image& image)>;
    void Horizontal(Function filter_specifier, Image& image) const;
    void Vertical(Function filter_specifier, Image& image) const;
    void Central(Function filter_specifier, Image& image) const;
    void DiagonalMain(Function filter_specifier, Image& image) const;
    void DiagonalSide(Function filter_specifier, Image& image) const;
    static Color LinearFilterSpecifier(size_t width, size_t height, size_t start_w, size_t start_h, int inv,
                                       Image& image);
    static Color ExponentialFilterSpecifier(size_t width, size_t height, size_t start_w, size_t start_h, int inv,
                                            Image& image);
    static Color ParabolicFilterSpecifier(size_t width, size_t height, size_t start_w, size_t start_h, int inv,
                                          Image& image);
    GradientDirections parameter_direction_;
    GradientFunctions parameter_function_;
    bool parameter_inv_ = false;
};