project(
  'jsonbench',
  'c', 'cpp',

  default_options: {
    'b_ndebug': 'if-release',

    'c_std': 'c17',
    'cpp_std': 'c++20',

    'warning_level': '3',
  }
)

subproject('google-benchmark')

# JSON libraries under test
subproject('cjson')
subproject('nlohmann_json')
subproject('rapidjson')
subproject('simdjson')
subproject('yyjson')

benchmark = dependency('benchmark')
cjson     = dependency('libcjson')
nlohmann  = dependency('nlohmann_json')
rapidjson = dependency('rapidjson')
simdjson  = dependency('simdjson')
yyjson    = dependency('yyjson')

executable(
  'jsonbench',
  sources: files(
    'src/main.cpp',
  ),

  dependencies: [
    benchmark,
    cjson,
    nlohmann,
    rapidjson,
    simdjson,
    yyjson,
  ]
)

postconf_sh = find_program('tools/postconf.sh')
meson.add_postconf_script(postconf_sh)
