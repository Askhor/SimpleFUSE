#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include "errors.hpp"
#include "fileinfo.hpp"
#include <vector>

namespace sf {

class Interface {
  public:
    virtual FileInfo get_info(path file) = 0;
    virtual void read(path file, char *buffer, uint64_t size) = 0;
    virtual void write(path file, char *buffer, uint64_t size) = 0;
    virtual vector<string> list(path folder) = 0;
};

} // namespace sf

#endif
