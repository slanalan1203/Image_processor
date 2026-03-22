#include "Filters.h"

void SharpeningFilter::UsingFilter(Image& image) {
    MatrixFilter::IterationOnImage(MatrixFilter::FilterSpecifier, image, SharpeningMatrix, -1);
}
