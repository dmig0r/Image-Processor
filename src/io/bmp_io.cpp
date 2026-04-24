#include "bmp_io.h"
#include <fstream>
#include <stdexcept>

const int FIVE = 5;
const int SIX = 6;
const int SEVEN = 7;  // отсылка на шестьдесят седьмого
const int EIGHT = 8;
const int NINE = 9;
const int TEN = 10;
const int ELEVEN = 11;
const int TWELVE = 12;
const int THIRTEEN = 13;
const int FOURTEEN = 14;
const int FIVETEEN = 15;
const int SIXTEEN = 16;
const int TWENTY_FOUR = 24;
const double MAX_COLOR = 255.0;

int BmpIO::GetPadding(int width) {
    return (4 - (width * 3) % 4) % 4;
}

Image BmpIO::Load(const std::string &path) {
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for reading: " + path);
    }
    unsigned char bmp_header[BMP_HEADER_SIZE];
    file.read(reinterpret_cast<char *>(bmp_header), BMP_HEADER_SIZE);
    if (bmp_header[0] != 'B' || bmp_header[1] != 'M') {
        throw std::invalid_argument("File is not a valid BMP image.");
    }
    int data_offset = bmp_header[TEN] + (bmp_header[ELEVEN] << EIGHT) + (bmp_header[TWELVE] << SIXTEEN) +
                      (bmp_header[THIRTEEN] << TWENTY_FOUR);
    unsigned char dib_header[DIB_HEADER_SIZE];
    file.read(reinterpret_cast<char *>(dib_header), DIB_HEADER_SIZE);
    int width =
        dib_header[4] + (dib_header[FIVE] << EIGHT) + (dib_header[SIX] << SIXTEEN) + (dib_header[SEVEN] << TWENTY_FOUR);
    int height = dib_header[EIGHT] + (dib_header[NINE] << EIGHT) + (dib_header[TEN] << SIXTEEN) +
                 (dib_header[ELEVEN] << TWENTY_FOUR);
    int bits_per_pixel = dib_header[FOURTEEN] + (dib_header[FIVETEEN] << EIGHT);
    if (bits_per_pixel != TWENTY_FOUR) {
        throw std::invalid_argument("Only TWENTY_FOUR-bit BMP files are supported.");
    }
    Image image(width, height);
    int padding = GetPadding(width);
    file.seekg(data_offset, std::ios::beg);
    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            unsigned char color[3];
            file.read(reinterpret_cast<char *>(color), 3);
            double b = static_cast<double>(color[0]) / MAX_COLOR;
            double g = static_cast<double>(color[1]) / MAX_COLOR;
            double r = static_cast<double>(color[2]) / MAX_COLOR;

            image.SetPixel(x, y, Color(r, g, b));
        }
        file.ignore(padding);
    }

    return image;
}

void BmpIO::Save(const std::string &path, const Image &image) {
    std::ofstream file(path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing: " + path);
    }

    int width = image.GetWidth();
    int height = image.GetHeight();
    int padding = GetPadding(width);

    int file_size = BMP_HEADER_SIZE + DIB_HEADER_SIZE + (width * 3 + padding) * height;

    unsigned char bmp_header[BMP_HEADER_SIZE] = {0};
    bmp_header[0] = 'B';
    bmp_header[1] = 'M';
    bmp_header[2] = static_cast<unsigned char>(file_size);
    bmp_header[3] = static_cast<unsigned char>(file_size >> EIGHT);
    bmp_header[4] = static_cast<unsigned char>(file_size >> SIXTEEN);
    bmp_header[FIVE] = static_cast<unsigned char>(file_size >> TWENTY_FOUR);
    bmp_header[TEN] = BMP_HEADER_SIZE + DIB_HEADER_SIZE;
    unsigned char dib_header[DIB_HEADER_SIZE] = {0};
    dib_header[0] = DIB_HEADER_SIZE;
    dib_header[4] = static_cast<unsigned char>(width);
    dib_header[FIVE] = static_cast<unsigned char>(width >> EIGHT);
    dib_header[SIX] = static_cast<unsigned char>(width >> SIXTEEN);
    dib_header[SEVEN] = static_cast<unsigned char>(width >> TWENTY_FOUR);
    dib_header[EIGHT] = static_cast<unsigned char>(height);
    dib_header[NINE] = static_cast<unsigned char>(height >> EIGHT);
    dib_header[TEN] = static_cast<unsigned char>(height >> SIXTEEN);
    dib_header[ELEVEN] = static_cast<unsigned char>(height >> TWENTY_FOUR);
    dib_header[TWELVE] = 1;
    dib_header[FOURTEEN] = TWENTY_FOUR;
    file.write(reinterpret_cast<char *>(bmp_header), BMP_HEADER_SIZE);
    file.write(reinterpret_cast<char *>(dib_header), DIB_HEADER_SIZE);

    unsigned char padding_bytes[3] = {0, 0, 0};

    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            Color pixel = image.GetPixel(x, y);
            unsigned char b = static_cast<unsigned char>(pixel.b * MAX_COLOR);
            unsigned char g = static_cast<unsigned char>(pixel.g * MAX_COLOR);
            unsigned char r = static_cast<unsigned char>(pixel.r * MAX_COLOR);

            unsigned char color[] = {b, g, r};
            file.write(reinterpret_cast<char *>(color), 3);
        }
        file.write(reinterpret_cast<char *>(padding_bytes), padding);
    }
}
