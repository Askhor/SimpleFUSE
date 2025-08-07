#ifndef SIMPLEFUSE_HPP
#define SIMPLEFUSE_HPP

#include "interface.hpp"
#include "util.hpp"

namespace sf {

int mount(sptr<Interface> i, path mountpoint);

}

#endif
