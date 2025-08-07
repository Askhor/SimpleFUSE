#ifndef FILEINFO_HPP
#define FILEINFO_HPP

#include "errors.hpp"

namespace sf {

enum class FileType { FILE, FOLDER };

struct FileInfo {
    FileType type;
    uint64_t size;
    uint64_t mod;
    bool write;
};

} // namespace sf

#endif
