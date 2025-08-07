#include "impl.hpp"
#include "iostream"
#include "string.h"

using namespace sf;

#define sfi sf::impl
#define cache (GET_THE_CACHE())
#define READ S_IRUSR
#define WRITE S_IWUSR

void *sfi::init(fuse_conn_info *conn) {
    return nullptr;
}

int sfi::getattr(const char *file, struct stat *result) {
    memset(result, 0, sizeof(struct stat));

    FileInfo info;

    try {
        info = cache->get_info(path(file));
    } catch (_IO io) {
        perror(io.error().c_str());
        return -ENOENT;
    }

    result->st_atim.tv_sec = info.mod;
    result->st_ctim.tv_sec = info.mod;
    result->st_mtim.tv_sec = info.mod;
    result->st_nlink = 1;

    result->st_mode = READ;
    if (info.write)
        result->st_mode |= WRITE;
    switch (info.type) {
    case FileType::FILE:
        result->st_mode |= S_IFREG;
        break;
    case FileType::FOLDER:
        result->st_mode |= S_IFDIR;
        break;
    }

    return 0;
}

int sfi::readdir(const char *file, void *buf, fuse_fill_dir_t filler,
                 off_t offset, struct fuse_file_info *fi) {

    vector<string> files;

    try {
        files = cache->list(path(file));
    } catch (_IO io) {
        perror(io.error().c_str());
        return -ENOENT;
    }

    for (auto f : files) {
        filler(buf, f.c_str(), NULL, 0);
    }

    return 0;
}

int sfi::read(const char *file, char *buf, size_t size, off_t offset,
              struct fuse_file_info *fi) {
    FileInfo info;

    try {
        info = cache->get_info(file);
    } catch (_IO io) {
        perror(io.error().c_str());
        return -ENOENT;
    }

    if (info.type != FileType::FILE) {
        char *out;
        asprintf(&out, "%s: Cannot read a directory", file);
        perror(out);
        return -ENOENT;
    }
}

int sfi::write(const char *, const char *, size_t, off_t,
               struct fuse_file_info *) {
    return -ENOENT;
}
