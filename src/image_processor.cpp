#include <iostream>
#include "parser/cmd_parser.h"
#include "controller/filter_factory.h"
#include "image/image.h"
#include "io/bmp_io.h"

int main(int argc, char** argv) {
    try {
        CmdParser parser(argc, argv);

        if (parser.IsHelpRequested()) {
            CmdParser::PrintHelp();
            return 0;
        }
        Image img = BmpIO::Load(parser.GetInputPath());

        FilterFactory factory;
        for (const FilterDescription& desc : parser.GetFilters()) {
            std::unique_ptr<Filter> filter = factory.CreateFilter(desc);
            filter->Apply(img);
        }

        BmpIO::Save(parser.GetOutputPath(), img);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
