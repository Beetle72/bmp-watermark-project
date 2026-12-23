#include "bmp.h"
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Проверка работает и при сборке в Release.
void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: watermark_tests examples_directory\n";
        return 1;
    }

    try {
        const std::string dir = argv[1];
        BmpImage original;
        BmpImage mark;
        BmpImage expected;
        original.load(dir + "/test_original.bmp");
        mark.load(dir + "/test_watermark.bmp");
        expected.load(dir + "/test_expected.bmp");

        // 3x2 пикселя: строки различаются, каждая имеет 3 байта padding.
        const std::vector<std::uint8_t> original_pixels = {
            0, 10, 255, 250, 251, 252, 1, 2, 3,
            40, 100, 200, 255, 255, 255, 99, 80, 60
        };
        check(original.width() == 3 && original.height() == 2 &&
              original.bitDepth() == 24, "Wrong BMP dimensions");
        check(original.pixels() == original_pixels, "Wrong pixel order");
        std::cout << "OK: read BMP and skip padding\n";

        original.save("test_copy.bmp");
        BmpImage copy;
        copy.load("test_copy.bmp");
        check(copy.width() == 3 && copy.height() == 2 &&
              copy.pixels() == original_pixels, "Save/load mismatch");
        std::cout << "OK: save and load BMP\n";

        // Заранее рассчитанные значения BGR (сумма / 2).
        const std::vector<std::uint8_t> expected_pixels = {
            100, 20, 255, 250, 250, 251, 1, 2, 3,
            70, 100, 151, 255, 128, 127, 54, 45, 36
        };
        original.applyWatermark(mark);
        check(original.width() == 3 && original.height() == 2 &&
              original.pixels() == expected_pixels &&
              original.pixels() == expected.pixels(), "Wrong blend result");
        original.save("test_result.bmp");
        BmpImage result;
        result.load("test_result.bmp");
        check(result.pixels() == expected_pixels, "Wrong saved result");
        std::cout << "OK: blend colors and save expected result\n";

        copy.applyWatermark(copy);
        check(copy.pixels() == original_pixels, "Self-overlay changed image");
        std::cout << "OK: self-overlay\n";

        BmpImage different;
        different.load(dir + "/original.bmp");
        bool rejected = false;
        try {
            original.applyWatermark(different);
        } catch (const std::runtime_error&) {
            rejected = true;
        }
        check(rejected && original.pixels() == expected_pixels,
              "Different image sizes were accepted or original changed");
        std::cout << "OK: reject different sizes\n";

        std::ofstream invalid("test_invalid.bmp", std::ios::binary);
        invalid << "not a BMP";
        invalid.close();
        rejected = false;
        try {
            different.load("test_invalid.bmp");
        } catch (const std::runtime_error&) {
            rejected = true;
        }
        check(rejected, "Invalid BMP was accepted");
        std::cout << "OK: reject invalid BMP\n";
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << '\n';
        return 1;
    }

    std::cout << "All BMP tests passed\n";
    return 0;
}
