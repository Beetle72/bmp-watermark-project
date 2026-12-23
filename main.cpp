#include "bmp.h"
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: watermark original.bmp watermark.bmp result.bmp\n";
        return 1;
    }

    try {
        BmpImage original;
        BmpImage mark;

        original.load(argv[1]);
        mark.load(argv[2]);

        original.applyWatermark(mark);
        original.save(argv[3]);

        std::cout << "Saved: " << argv[3] << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}