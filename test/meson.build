cdata = configuration_data()
cdata.set_quoted('TESTDATADIR', meson.current_source_dir())
configure_file(input: 'pystd_testconfig.hpp.in',
  output: 'pystd_testconfig.hpp',
  configuration: cdata)

pystd2025_test = executable('pystd2025test', 'pystd2025/test_common.cpp',
  dependencies: stdlib_dep)

test('pystd2025', pystd2025_test)

pystd2026_test = executable('pystd2026test', 'pystd2026/test_common.cpp',
  dependencies: stdlib_dep)

test('pystd2026', pystd2026_test)

pystd2026_test_pathlib = executable('pystd2026test_pathlib', 'pystd2026/test_pathlib.cpp',
  dependencies: stdlib_dep)

test('pystd2026_pathlib', pystd2026_test_pathlib)

pystd2026_test_regex = executable('pystd2026test_regex', 'pystd2026/test_regex.cpp',
  dependencies: stdlib_dep)

test('pystd2026_regex', pystd2026_test_regex)

pystd2026_test_btree = executable('pystd2026test_btree', 'pystd2026/test_btree.cpp',
  dependencies: stdlib_dep)

test('pystd2026_btree', pystd2026_test_btree)

pystd2026_test_threading = executable('pystd2026test_threading', 'pystd2026/test_threading.cpp',
  dependencies: stdlib_dep)

test('pystd2026_threading', pystd2026_test_threading)

pystd2026_test_sorting = executable('pystd2026test_sorting', 'pystd2026/test_sorting.cpp',
  dependencies: stdlib_dep)

test('pystd2026_sorting', pystd2026_test_sorting)

test('timing', find_program('timingtest.py'),
  is_parallel: false)

pystd2026_test_statistics = executable('pystd2026test_statistics', 'pystd2026/test_statistics.cpp',
  dependencies: stdlib_dep)

test('pystd2026_statistics', pystd2026_test_statistics)

pystd2026_test_subprocess = executable('pystd2026test_subprocess', 'pystd2026/test_subprocess.cpp',
  dependencies: stdlib_dep)

test('pystd2026_subprocess', pystd2026_test_subprocess)
