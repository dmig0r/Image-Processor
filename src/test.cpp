#include <catch.hpp>
#include "image/color.h"
#include "image/image.h"
#include "filters/negative.h"
#include "filters/crop.h"
#include "filters/grayscale.h"
#include "parser/cmd_parser.h"
#include "controller/filter_factory.h"

TEST_CASE("ColorInitialization") {
    Color default_color;
    CHECK(default_color.r == 0.0);
    CHECK(default_color.g == 0.0);
    CHECK(default_color.b == 0.0);

    Color custom_color(0.5, 0.2, 1.0);
    CHECK(custom_color.r == 0.5);
    CHECK(custom_color.g == 0.2);
    CHECK(custom_color.b == 1.0);
}

TEST_CASE("ImageDimensionsAndPixelAccess") {
    Image img(10, 20);
    
    CHECK(img.GetWidth() == 10);
    CHECK(img.GetHeight() == 20);

    img.SetPixel(5, 5, Color(1.0, 1.0, 1.0));
    Color p = img.GetPixel(5, 5);
    
    CHECK(p.r == 1.0);
    CHECK(p.g == 1.0);
    CHECK(p.b == 1.0);

    Color out_of_bounds = img.GetPixel(100, 100);
    CHECK(out_of_bounds.r == 0.0);
    CHECK(out_of_bounds.g == 0.0);
    CHECK(out_of_bounds.b == 0.0);
}

TEST_CASE("NegativeFilter") {
    Image img(1, 1);
    img.SetPixel(0, 0, Color(0.2, 0.4, 0.8));

    NegativeFilter neg_filter;
    neg_filter.Apply(img);

    Color result = img.GetPixel(0, 0);
    CHECK(result.r == Approx(0.8));
    CHECK(result.g == Approx(0.6));
    CHECK(result.b == Approx(0.2));
}

#include "filters/crop.h"
#include "filters/grayscale.h"
#include "parser/cmd_parser.h"
#include "controller/filter_factory.h"

TEST_CASE("CropFilter", "[Filters]") {
    Image img(100, 100);

    CropFilter crop1(50, 40);
    crop1.Apply(img);
    CHECK(img.GetWidth() == 50);
    CHECK(img.GetHeight() == 40);

    Image img2(10, 10);
    CropFilter crop2(20, 20);
    crop2.Apply(img2);
    CHECK(img2.GetWidth() == 10);
    CHECK(img2.GetHeight() == 10);
}

TEST_CASE("GrayscaleFilter", "[Filters]") {
    Image img(1, 1);
    img.SetPixel(0, 0, Color(0.1, 0.5, 0.9));

    GrayscaleFilter gs;
    gs.Apply(img);

    Color result = img.GetPixel(0, 0);
    double expected = 0.299 * 0.1 + 0.587 * 0.5 + 0.114 * 0.9;

    CHECK(result.r == Approx(expected));
    CHECK(result.g == Approx(expected));
    CHECK(result.b == Approx(expected));
}

TEST_CASE("CmdParser Valid Arguments", "[Parser]") {
    const char* argv[] = {"./image_processor", "in.bmp", "out.bmp", "-crop", "800", "600", "-neg"};
    int argc = 7;

    CmdParser parser(argc, const_cast<char**>(argv));

    CHECK(parser.IsHelpRequested() == false);
    CHECK(parser.GetInputPath() == "in.bmp");
    CHECK(parser.GetOutputPath() == "out.bmp");

    const auto& filters = parser.GetFilters();
    CHECK(filters.size() == 2);

    CHECK(filters[0].name == "crop");
    CHECK(filters[0].params.size() == 2);
    CHECK(filters[0].params[0] == "800");
    CHECK(filters[0].params[1] == "600");

    CHECK(filters[1].name == "neg");
    CHECK(filters[1].params.empty() == true);
}

TEST_CASE("CmdParser Exceptions", "[Parser]") {
    const char* argv_help[] = {"./image_processor"};
    CmdParser parser_help(1, const_cast<char**>(argv_help));
    CHECK(parser_help.IsHelpRequested() == true);

    const char* argv_err1[] = {"./image_processor", "in.bmp"};
    CHECK_THROWS_AS(CmdParser(2, const_cast<char**>(argv_err1)), std::invalid_argument);

    const char* argv_err2[] = {"./image_processor", "in.bmp", "out.bmp", "800", "-crop"};
    CHECK_THROWS_AS(CmdParser(5, const_cast<char**>(argv_err2)), std::invalid_argument);
}

TEST_CASE("FilterFactory Creations and Exceptions", "[Factory]") {
    FilterFactory factory;

    FilterDescription desc_neg{"neg", {}};
    CHECK_NOTHROW(factory.CreateFilter(desc_neg)); // Должно создаться без ошибок

    FilterDescription desc_unknown{"magic", {}};
    CHECK_THROWS_AS(factory.CreateFilter(desc_unknown), std::invalid_argument);

    FilterDescription desc_crop_bad1{"crop", {"800"}};
    CHECK_THROWS_AS(factory.CreateFilter(desc_crop_bad1), std::invalid_argument);

    FilterDescription desc_crop_bad2{"crop", {"800", "hello"}};
    CHECK_THROWS_AS(factory.CreateFilter(desc_crop_bad2), std::invalid_argument);

    FilterDescription desc_blur_bad{"blur", {"1.5", "2.0"}};
    CHECK_THROWS_AS(factory.CreateFilter(desc_blur_bad), std::invalid_argument);
}
