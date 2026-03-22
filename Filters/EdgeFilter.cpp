#include "Filters.h"

EdgeThresholdFilter::EdgeThresholdFilter(float threshold) : threshold_param_(threshold) {
}

void EdgeThresholdFilter::UsingFilter(Image &image) {
    GreyFilter grey_filter;
    grey_filter.UsingFilter(image);
    MatrixFilter::IterationOnImage(MatrixFilter::FilterSpecifier, image, EdgeMatrix, threshold_param_);
}