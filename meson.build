project('simplefuse', ['cpp', 'c'], default_options: ['cpp_std=c++17'], version: '0.1')

# include directory
inc = include_directories('include')

fuse = dependency('fuse')

src_files = ['.'.join(meson.project_name(), 'cpp'),
            'src/impl.cpp']
depends = [fuse]

simplefuse = library(meson.project_name(),src_files , include_directories: inc, cpp_args: '-DPROGRAM_VERSION="@0@"'.format(meson.project_version()), dependencies: depends)

executable('test_cmd', 'test_cmd.cpp', link_with: simplefuse, include_directories: inc)
