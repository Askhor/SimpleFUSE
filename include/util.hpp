#ifndef UTIL_HPP
#define UTIL_HPP

#define FUSE_USE_VERSION 31
#include <fuse.h>
#include <memory>

using namespace std;

#define CAST(T) std::dynamic_pointer_cast<T>
#define MKSH(T) std::make_shared<T>
template <typename T> using sptr = shared_ptr<T>;

#endif
