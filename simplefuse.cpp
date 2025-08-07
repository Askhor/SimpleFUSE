#include "simplefuse.hpp"
#include "cache.hpp"
#include "impl.hpp"

namespace sf {

sptr<Cache> THE_CACHE = nullptr;

namespace impl {
sptr<Cache> GET_THE_CACHE() {
    return THE_CACHE;
}
} // namespace impl

int mount(sptr<Interface> i, path mountpoint) {
    if (THE_CACHE != nullptr)
        throw _Unsupported(
            "Multiple file systems in one binary are unsupported");

    sptr<Cache> c = make_shared<Cache>(i);
    THE_CACHE = c;

    fuse_operations operations;

    operations.init = impl::init;
    operations.getattr = impl::getattr;
    operations.read = impl::read;
    operations.write = impl::write;
    operations.readdir = impl::readdir;

    string mp_str = mountpoint.string();

    const char *args[] = {"", "-s", "-o", "auto_unmount", "-f", mp_str.c_str()};

    return fuse_main(sizeof(args) / sizeof(char *), (char **)&args, &operations,
                     nullptr);
}

} // namespace sf
