#ifndef IMPL_HPP
#define IMPL_HPP

#include "cache.hpp"

namespace sf {
namespace impl {

sptr<Cache> GET_THE_CACHE();
void *init(fuse_conn_info *conn);
int getattr(const char *path, struct stat *result);
int readdir(const char *path, void *buf, fuse_fill_dir_t filler, off_t offset,
            struct fuse_file_info *fi);
int read(const char *path, char *buf, size_t size, off_t offset,
         struct fuse_file_info *fi);
int write(const char *, const char *, size_t, off_t, struct fuse_file_info *);
} // namespace impl
} // namespace sf

#endif
