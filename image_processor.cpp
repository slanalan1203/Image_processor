#include "image_processor.h"

int main(int argc, char **argv) {
    Image image;
    StorageOfFilters storage(argc);
    try {
        storage.GetInfoFromConsole(argc, argv, storage, image);
    } catch (std::exception &exception) {
        std::cout << "Wrong input";
        return 0;
    }
    try {
        image.ReadData(image.GetInputPath());
    } catch (std::exception &exception) {
        std::cout << "Wrong file";
        return 0;
    }
    storage.UseFilters(image);
    image.WriteData(image.GetOutputPath());
    return 0;
}
