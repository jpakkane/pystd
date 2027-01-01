cdata = configuration_data()
cdata.set_quoted('TESTDATADIR', meson.current_source_dir())
configure_file(input: 'pystd_testconfig.hpp.in',
  output: 'pystd_testconfig.hpp',
  configuration: cdata)

pystd2025_test = executable('pystd2025test', 'pystd2025/test_common.cpp',
  dependencies: stdlib_dep)

test('pystd2025', pystd2025_test)

p2026_tests = ['common',
  'pathlib',
  'regex',
  'btree',
  'threading',
  'sorting',
  'statistics',
  'subprocess',
]

foreach testname : p2026_tests
  exename = 'pystd2026test_@0@'.format(testname)
  sourcename = 'pystd2026/test_@0@.cpp'.format(testname)
  testname = 'pystd2026_@0@'.format(testname)

  test(testname, executable(exename, sourcename, dependencies: stdlib_dep))
endforeach

p2027_tests = ['common',
  'pathlib',
  'regex',
  'btree',
  'threading',
  'sorting',
  'statistics',
  'subprocess',
]

foreach testname : p2027_tests
  exename = 'pystd2027test_@0@'.format(testname)
  sourcename = 'pystd2027/test_@0@.cpp'.format(testname)
  testname = 'pystd2027_@0@'.format(testname)

  test(testname, executable(exename, sourcename, dependencies: stdlib_dep))
endforeach

test('timing', find_program('timingtest.py'),
  is_parallel: false)
