#pragma once

#include <string>
#include "../image/image.h"

class BmpIO {
public:
    static Image Load(const std::string &path);

    static void Save(const std::string &path, const Image &image);

private:
    static const int BMP_HEADER_SIZE = 14;
    static const int DIB_HEADER_SIZE = 40;

    static int GetPadding(int width);
};
