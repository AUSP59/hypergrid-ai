project('hypergrid-ai', 'cpp', default_options: ['cpp_std=c++20'])

src = files()
src += glob('src/**.cpp')
inc = include_directories('include')

libhyper = static_library('hypergrid', src, include_directories: inc)
executable('hypergrid_cli', 'apps/hypergrid_cli.cpp', link_with: libhyper, include_directories: inc)
test('unit', executable('unit_tests', 'tests/test_core.cpp', link_with: libhyper, include_directories: inc))
