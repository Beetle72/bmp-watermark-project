#include "bmp.h"
#include <fstream>
#include <limits>
#include <stdexcept>

#pragma pack(push, 1)
struct BitMapFileHeader {
    std::uint16_t type;
    std::uint32_t filesize;
    std::uint16_t rev1;
    std::uint16_t rev2;
    std::uint32_t pixoffset;
};

struct BitMapInfoHeader {
    std::uint32_t headersize;
    std::int32_t width;
    std::int32_t height;
    std::uint16_t planes;
    std::uint16_t bitsperpix;
    std::uint32_t compression;
    std::uint32_t imagesize;
    std::int32_t xpixpermeter;
    std::int32_t ypixpermeter;
    std::uint32_t colorsused;
    std::uint32_t importantcolors;
};
#pragma pack(pop)

static_assert(sizeof(BitMapFileHeader) == 14);
static_assert(sizeof(BitMapInfoHeader) == 40);
constexpr std::uint32_t HEADER_SIZE = 54;

void BmpImage::load(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open: " + path);
    }

    BitMapFileHeader fh{};
    BitMapInfoHeader ih{};
    file.read(reinterpret_cast<char*>(&fh), sizeof(fh));
    file.read(reinterpret_cast<char*>(&ih), sizeof(ih));

    // Поддерживаем только несжатый 24-битный BMP v3 с положительной высотой.
    if (!file || fh.type != 0x4D42 || ih.headersize != 40 ||
        ih.planes != 1 || ih.bitsperpix != 24 || ih.compression != 0 ||
        ih.width <= 0 || ih.height <= 0 || fh.pixoffset < HEADER_SIZE) {
        throw std::runtime_error("Unsupported BMP: " + path);
    }

    // 64-битный тип позволяет выполнить расчёты размеров без переполнения.
    const std::uint64_t row = 3ULL * ih.width;
    const std::uint64_t padding = (4 - row % 4) % 4;
    const std::uint64_t image_size = (row + padding) * ih.height;

    if (image_size > std::numeric_limits<std::uint32_t>::max() - HEADER_SIZE ||
        row * ih.height > std::numeric_limits<std::size_t>::max() ||
        row > static_cast<std::uint64_t>(std::numeric_limits<std::streamsize>::max())) {
        throw std::runtime_error("BMP is too large");
    }

    // Проверяем, что все заявленные пиксельные данные присутствуют в файле.
    file.seekg(0, std::ios::end);
    const auto file_size = file.tellg();
    if (file_size < 0 ||
        static_cast<std::uint64_t>(file_size) < fh.pixoffset + image_size) {
        throw std::runtime_error("Truncated BMP: " + path);
    }
    file.seekg(fh.pixoffset, std::ios::beg);

    std::vector<std::uint8_t> pixels(static_cast<std::size_t>(row * ih.height));
    for (int i = 0; i < ih.height; ++i) {
        // BMP с положительной высотой хранит нижнюю строку первой.
        const auto y = static_cast<std::size_t>(ih.height - 1 - i);
        file.read(reinterpret_cast<char*>(pixels.data() + y * row),
                  static_cast<std::streamsize>(row));
        file.ignore(static_cast<std::streamsize>(padding));

        if (!file) {
            throw std::runtime_error("Cannot read BMP pixels: " + path);
        }
    }

    width_ = ih.width;
    height_ = ih.height;
    bit_depth_ = ih.bitsperpix;
    pixels_.swap(pixels);
}

void BmpImage::save(const std::string& path) const {
    if (pixels_.empty()) {
        throw std::runtime_error("No image loaded");
    }

    const std::size_t row = static_cast<std::size_t>(width_) * 3;
    const std::size_t padding = (4 - row % 4) % 4;
    const auto image_size = static_cast<std::uint32_t>((row + padding) * height_);

    // Создаём новые заголовки для несжатого BMP v3.
    BitMapFileHeader fh{};
    fh.type = 0x4D42;
    fh.filesize = HEADER_SIZE + image_size;
    fh.pixoffset = HEADER_SIZE;

    BitMapInfoHeader ih{};
    ih.headersize = sizeof(ih);
    ih.width = width_;
    ih.height = height_;
    ih.planes = 1;
    ih.bitsperpix = bit_depth_;
    ih.imagesize = image_size;

    std::ofstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot create: " + path);
    }

    file.write(reinterpret_cast<const char*>(&fh), sizeof(fh));
    file.write(reinterpret_cast<const char*>(&ih), sizeof(ih));

    const char zeros[3]{};
    for (int i = 0; i < height_; ++i) {
        const auto y = static_cast<std::size_t>(height_ - 1 - i);
        file.write(reinterpret_cast<const char*>(pixels_.data() + y * row),
                   static_cast<std::streamsize>(row));
        file.write(zeros, static_cast<std::streamsize>(padding));
    }
    file.close();
    if (!file) {
        throw std::runtime_error("Cannot save BMP: " + path);
    }
}

// Накладываем водяной знак одинакового размера с прозрачностью 50%.
void BmpImage::applyWatermark(const BmpImage& mark) {
    if (pixels_.empty() || mark.pixels_.empty()) {
        throw std::runtime_error("Load both images first");
    }

    if (width_ != mark.width_ || height_ != mark.height_) {
        throw std::runtime_error("Image sizes do not match");
    }

    for (std::size_t i = 0; i < pixels_.size(); ++i) {
        int sum = static_cast<int>(pixels_[i]) +
                  static_cast<int>(mark.pixels_[i]);

        pixels_[i] = static_cast<std::uint8_t>(sum / 2);
    }
}
