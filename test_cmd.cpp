#include "simplefuse.hpp"
#include "tclap/CmdLine.h"
#include "util.hpp"
#include <iostream>
#include <string.h>

#define PR(LOC)                                                                \
    if (verbose)                                                               \
        cout << #LOC << endl;

using namespace TCLAP;

bool verbose;

class MyInterface final : public sf::Interface {
  public:
    virtual sf ::FileInfo get_info(path file) {
        PR(INFO)

        if (file == path("/"))
            return {sf::FileType::FOLDER, 0, 0, true};
        if (file == path("/hi.txt"))
            return {sf::FileType::FILE, 3, 0, false};

        throw sf::_IO(file, "File does not exist");
    }
    virtual void read(path file, char *buffer, uint64_t size) {
        PR(READ)

        memcpy(buffer, "hi!", size);
    }
    virtual void write(path file, char *buffer, uint64_t size) {
        PR(WRITE)

        throw sf::_Unsupported("File is read only");
    }
    virtual vector<string> list(path folder) {
        PR(LIST)

        vector<string> out;

        if (folder == path("/"))
            out.push_back("hi.txt");

        return out;
    }
};

int main(int argc, char **argv) {
    CmdLine cmd("Test command", ' ', "0.0");
    SwitchArg v("v", "verbose", "Print more information", cmd);
    cmd.parse(argc, argv);

    verbose = v.getValue();
    if (verbose)
        std::cout << "Hello, World!" << std::endl;

    mount(CAST(sf::Interface)(MKSH(MyInterface)()),
          path("/home/j-guenthner/.mounted/test"));
}
