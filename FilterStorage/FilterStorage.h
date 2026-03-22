#pragma once

#include "../Filters/Filters.h"

class StorageOfFilters {
public:
    class WrongInputException : public std::exception {};
    explicit StorageOfFilters(int max_number);
    void UseFilters(Image& image);
    void GetInfoFromConsole(int argc, char** argv, StorageOfFilters& storage, Image& image);

private:
    std::vector<GreyFilter> grey_filters_;
    std::vector<NegativeFilter> negative_filters_;
    std::vector<CropFilter> crop_filters_;
    std::vector<SharpeningFilter> sharpening_filters_;
    std::vector<EdgeThresholdFilter> edge_filters_;
    std::vector<GaussianBlurFilter> gauss_filters_;
    std::vector<GradientFilter> gradient_filter_;
    std::vector<Filter*> queue_;
    int grey_counter_ = 0;
    int neg_counter_ = 0;
    int crop_counter_ = 0;
    int edge_counter_ = 0;
    int gauss_counter_ = 0;
    int sharp_counter_ = 0;
    int gradient_counter_ = 0;
    int max_number_ = 0;
};