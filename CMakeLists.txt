cmake_minimum_required (VERSION 3.15)

if (POLICY CMP0091)
  cmake_policy(SET CMP0091 NEW)
endif()

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("Quest")

set(BUILD_SHARED_LIBS OFF)

add_executable (Quest WIN32 "src/Quest.cpp" "src/Quest.h" "src/Watchdog.h" "src/Watchdog.cpp" "src/resource.h" "src/Quest.rc")

set_property(TARGET Quest PROPERTY CXX_STANDARD 20)

if (MSVC)
  target_compile_options(Quest PRIVATE /source-charset:utf-8 /execution-charset:windows-1251)
  set_property(TARGET Quest PROPERTY
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()