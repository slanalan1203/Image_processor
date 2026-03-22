#include "FilterStorage.h"

StorageOfFilters::StorageOfFilters(int max_number) : max_number_(max_number) {
    grey_filters_ = std::vector<GreyFilter>(max_number_);
    negative_filters_ = std::vector<NegativeFilter>(max_number_);
    crop_filters_ = std::vector<CropFilter>(max_number_);
    sharpening_filters_ = std::vector<SharpeningFilter>(max_number_);
    edge_filters_ = std::vector<EdgeThresholdFilter>(max_number_);
    gauss_filters_ = std::vector<GaussianBlurFilter>(max_number_);
    gradient_filter_ = std::vector<GradientFilter>(max_number_);
}

void StorageOfFilters::GetInfoFromConsole(int argc, char** argv, StorageOfFilters& storage, Image& image) {
    std::vector<std::string> parameters;
    if (argc < 3) {
        throw StorageOfFilters::WrongInputException();
    }

    for (int i = 0; i < argc; ++i) {
        parameters.push_back(argv[i]);
    }

    image.SetInputPath(parameters[1]);
    image.SetOutputPath(parameters[2]);
    const std::string input_path = image.GetInputPath();
    if (input_path.size() < 4 || input_path.substr(input_path.size() - 4) != ".bmp") {
        throw StorageOfFilters::WrongInputException();
    }

    size_t counter = 3;
    while (static_cast<int>(counter) < argc) {
        if (parameters[counter] == "-gs") {
            storage.grey_filters_[grey_counter_] = GreyFilter();
            storage.queue_.push_back(&grey_filters_[grey_counter_]);
            ++grey_counter_;
        } else if (parameters[counter] == "-neg") {
            storage.negative_filters_[neg_counter_] = NegativeFilter();
            storage.queue_.push_back(&negative_filters_[neg_counter_]);
            ++neg_counter_;
        } else if (parameters[counter] == "-crop") {
            if (counter + 2 >= parameters.size()) {
                throw StorageOfFilters::WrongInputException();
            } else {
                char* end1 = &parameters[counter + 1][0] + parameters[counter + 1].size();
                char* end2 = &parameters[counter + 2][0] + parameters[counter + 2].size();
                size_t new_w = std::strtol(parameters[counter + 1].c_str(), &end1, INT_BASE);
                size_t new_h = std::strtol(parameters[counter + 2].c_str(), &end2, INT_BASE);
                if (new_w * new_h > 0) {
                    storage.crop_filters_[crop_counter_] = CropFilter(new_w, new_h);
                    storage.queue_.push_back(&crop_filters_[crop_counter_]);
                    ++crop_counter_;
                    counter += 2;
                } else {
                    throw StorageOfFilters::WrongInputException();
                }
            }
        } else if (parameters[counter] == "-sharp") {
            storage.sharpening_filters_[sharp_counter_] = SharpeningFilter();
            storage.queue_.push_back(&sharpening_filters_[sharp_counter_]);
            ++sharp_counter_;
        } else if (parameters[counter] == "-edge") {
            if (counter + 1 >= parameters.size()) {
                throw StorageOfFilters::WrongInputException();
            } else {
                std::string string = parameters[counter + 1] + "a";
                float threshold = static_cast<float>(atof(string.c_str()));
                if (threshold > 0) {
                    storage.edge_filters_[edge_counter_] = EdgeThresholdFilter(threshold);
                    storage.queue_.push_back(&edge_filters_[edge_counter_]);
                    ++counter;
                    ++edge_counter_;
                } else {
                    throw StorageOfFilters::WrongInputException();
                }
            }
        } else if (parameters[counter] == "-blur") {
            if (counter + 1 >= parameters.size()) {
                throw StorageOfFilters::WrongInputException();
            } else {
                std::string string = parameters[counter + 1] + "a";
                float sigma = static_cast<float>(atof(string.c_str()));
                if (sigma > 0) {
                    storage.gauss_filters_[gauss_counter_] = GaussianBlurFilter(sigma);
                    storage.queue_.push_back(&gauss_filters_[gauss_counter_]);
                    ++counter;
                    ++gauss_counter_;
                } else {
                    throw StorageOfFilters::WrongInputException();
                }
            }
        } else if (parameters[counter] == "-gradient") {
            if (counter + 3 >= parameters.size()) {
                throw StorageOfFilters::WrongInputException();
            } else {
                storage.gradient_filter_[gradient_counter_] =
                    GradientFilter(parameters[counter + 1], parameters[counter + 2], parameters[counter + 3]);
                storage.queue_.push_back(&gradient_filter_[gradient_counter_]);
                counter += 3;
                ++gradient_counter_;
            }
        } else {
            throw StorageOfFilters::WrongInputException();
        }
        ++counter;
    }
}

void StorageOfFilters::UseFilters(Image& image) {
    for (auto filter : queue_) {
        filter->UsingFilter(image);
    }
}
