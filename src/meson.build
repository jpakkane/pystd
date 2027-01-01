stdlib = static_library('pystd',
  'pystd_common.cpp',

  'pystd2025/common.cpp',
  'pystd2025/regex.cpp',
  'pystd2025/filesystem.cpp',
  'pystd2025/tables.cpp',
  'pystd2025/threading.cpp',

  'pystd2026/argparse.cpp',
  'pystd2026/common.cpp',
  'pystd2026/math_integer.cpp',
  'pystd2026/pathlib.cpp',
  'pystd2026/regex.cpp',
  'pystd2026/shutil.cpp',
  'pystd2026/subprocess.cpp',
  'pystd2026/tables.cpp',
  'pystd2026/tempfile.cpp',
  'pystd2026/thread_executor.cpp',
  'pystd2026/threading.cpp',

  'pystd2027/argparse.cpp',
  'pystd2027/common.cpp',
  'pystd2027/math_integer.cpp',
  'pystd2027/pathlib.cpp',
  'pystd2027/regex.cpp',
  'pystd2027/shutil.cpp',
  'pystd2027/subprocess.cpp',
  'pystd2027/tables.cpp',
  'pystd2027/tempfile.cpp',
  'pystd2027/thread_executor.cpp',
  'pystd2027/threading.cpp',

  include_directories: '../include',
  dependencies: pcre_dep)

stdlib_dep = declare_dependency(include_directories: '../include',
  dependencies: m_dep,
  link_with: stdlib)
