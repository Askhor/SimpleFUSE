#ifndef CACHE_HPP
#define CACHE_HPP

#include "interface.hpp"
#include "util.hpp"

namespace sf {

class Cache final {
  private:
    sptr<Interface> i;

  public:
    Cache(sptr<Interface> i) {
        this->i = i;
    }

    virtual FileInfo get_info(path file) {
        return i->get_info(file);
    }
    virtual int read(path file, char *buffer, uint64_t start, uint64_t length) {
        /*        size_t len = info.size;

                if (offset < len) {
                    if (offset + size > len)
                        size = len - offset;
                    memcpy(buf, offset, size);
                } else
                    size = 0;

                return size;*/
        return 0;
    }
    virtual int write(path file, char *buffer, uint64_t start,
                      uint64_t length) {
        return 0;
    }
    virtual vector<string> list(path folder) {
        return i->list(folder);
    }
};

} // namespace sf

#endif
