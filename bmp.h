#pragma once

#include <cstdint>
#include <string>
#include <vector>

class BmpImage {
public:
    void load(const std::string& path);
    void save(const std::string& path) const;
    void applyWatermark(const BmpImage& mark);

    int width() const { return width_; }
    int height() const { return height_; }
    int bitDepth() const { return bit_depth_; }
    const std::vector<std::uint8_t>& pixels() const { return pixels_; }

private:
    std::int32_t width_ = 0;
    std::int32_t height_ = 0;
    std::uint16_t bit_depth_ = 24;

    // Цвета B, G, R. Строки хранятся сверху вниз, без padding.
    std::vector<std::uint8_t> pixels_;
};
