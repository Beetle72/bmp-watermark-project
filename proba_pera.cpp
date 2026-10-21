#include <iostream>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <algorithm>
#pragma pack(push, 1)
struct BitMapFileHeader{
    uint16_t type; //сигнатура BM
    uint32_t filesize; //размер всего файла
    uint16_t rev1; //зарезервированное поле
    uint16_t rev2; //зарезервированное поле
    uint32_t pixoffset; //смещение начала пикселей
};
struct BitMapInfoHeader{
    uint32_t headersize; 
    uint32_t width; 
    uint32_t height; 
    uint16_t planes; 
    uint16_t bitsperpix; 
    uint32_t compression; 
    uint32_t imagesize; 
    int32_t xpixpermeter; 
    int32_t ypixpermeter; 
    uint32_t colorsused; 
    uint32_t impotrantcolors; 
};
#pragma pack(pop)
static_assert(sizeof(BitMapFileHeader) == 14);
static_assert(sizeof(BitMapInfoHeader) == 40);
///static_assert проверяет условие на этапе компиляции. Если размер структуры окажется неправильным, компилятор сообщит об ошибке.
int main(int argc, char** argv){
std::ifstream file("zalupa1.bmp", std::ios::binary);
if(!file){
    std::cerr << "Cannot open that file\n";
    return 1;
}
BitMapFileHeader fileheader;
file.read( //читает указанное кол во байтов из файла и помещает их в память
    reinterpret_cast<char*>(&fileheader), //адрес памяти
    sizeof(fileheader) //кол-во байтов в структуре
);
BitMapInfoHeader infoheader;
file.read( //читает указанное кол во байтов из файла и помещает их в память
    reinterpret_cast<char*>(&infoheader), //адрес памяти
    sizeof(infoheader) //кол-во байтов в структуре
);
if(!file){
    std::cerr << "ya hz chto proizoshlo\n";
    return 1;
}
if(fileheader.type != 0x4D42 ||
infoheader.headersize != 40 ||
infoheader.planes != 1 ||
infoheader.bitsperpix != 24 ||
infoheader.compression != 0 ||
infoheader.width <= 0 ||
infoheader.height <= 0 ||
infoheader.pixoffset <= 54 ){
    std::cerr << "Wrong BMP format\n";
    return 1;
}
std::size_t width = static_cast<std::size_t>(infoheader.width);
std::size_t height = static_cast<std::size_t>(infoheader.height);
std::size_t row_datasize = width * 3;
std::size_t paddington = (4 - row_datasize % 4) % 4;
std::size_t row_filesize = row_datasize + paddington;
const std::size_t max_size = std::numeric_limits<std::size_t>::max();
if(row_datasize > max_size - paddington || height > max_size / row_filesize){
    std::cerr << "Too big image\n";
    return 1;
}
std::size_t totsize = row_datasize * height;
std::size_t imagesize = row_filesize * height;
uint8_t* pixels = new (std::northrow) uint[totsize];
file.seekg(fileheader.pixoffset, std::ios::beg);
pixels = new uint8_t[totsize];
for (std::size_t coord_y = 0; coord_y < height; ++coord_y){
    std::size_t y = height - 1 - coord_y; // для хранения данных сверху вниз
    uint8_t* row = loadedpix + y * row_datasize;
    file.read(
    reinterpret_cast<char*>(row),
    static_cast<std::streamsize>(row_datasize)
    );
    if(!file){
        std::cerr << "cannot read line";
        return 1;
    } 
    file.ignore(static_cast<std::streamsize>(paddington));
    

}
BitMapFileHeader fileheader{}; // создаём структуры с нулевыми значениями
BitMapInfoHeader infoheader{};
fileheader.type = 0x4D42;
fileheader.filesize = static_cast<uint32_t>(headersize + imagesize);
fileheader.rev1 = 0;
fileheader.rev2 = 0;
fileheader.pixoffset = static_cast<uint32_t>(headersize);
infoheader.headersize = sizeof(BitMapInfoHeader);
infoheader.planes = 1;
infoheader.bitsperpix = 24;
infoheader.compression = 0;
infoheader.imagesize = static_cast<uint32_t>(imagesize);

std::ofstream fout("zalupa2.bmp", std::ios::binary);
if(!fout){
    std::cerr << "Cannot open output file\n";
    return 1;
}
fout.write(
    reinterpret_cast<const char *>(&fileheader),
    sizeof(fileheader)
);
fout.write(
    reinterpret_cast<const char *>(&infoheader),
    sizeof(infoheader)
);
char padbytes[3] = {0, 0, 0};

for (int coord_y = 0; coord_y < height; ++coord_y) {
    int y = height - 1 - coord_y;
    const uint8_t* row = pixels + y * row_datasize;
    fout.write(
        reinterpret_cast<const char*>(row),
        static_cast<std::streamsize>(row_datasize))
    }
    if (paddington > 0){
          out.write(padbytes, static_cast<std::streamsize>(paddington));
    }
}
