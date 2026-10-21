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
    uint32_t pixoffser; //смещение начала пикселей
};
struct BitMapInfoHeader{
    uint32_t hradersize; 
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
static_assert(sizeof(BitmapFileHeader) == 14);
static_assert(sizeof(BitmapInfoHeader) == 40);
///static_assert проверяет условие на этапе компиляции. Если размер структуры окажется неправильным, компилятор сообщит об ошибке.
int main(int argc, char** argv){
std::ifstream file("zalupa1.bmp", std::ios::binary);
if(!file){
    std::cerr << "Cannot open that file";
    return;
}
BitMapFileHeader fileheader;
file.read( //читает указанное кол во байтов из файла и помещает их в память
    reinterpret_cast<char*>(&fileheader), //адрес памяти
    sizeof(fileheader) //кол-во байтов в структуре
);
BitMapInfoHeader infoheader;
file.read( //читает указанное кол во байтов из файла и помещает их в память
    reinterpret_cast<char*>(&finfoheader), //адрес памяти
    sizeof(infoheader) //кол-во байтов в структуре
);
if(!file){
    std::cerr << "ya hz chto proizoshlo";
    return;
}
if(!(
fileheader.type == 0x4D42 &&
infoheader.hradersize == 40 &&
infoheader.planes == 1 &&
infoheader.bitsperpix == 24 &&
infoheader.compression == 0 &&
infoheader.width > 0 &&
infoheader.height> 0 &&
)){
    std::cerr << "Wrong data in files";
    return;
}
}
