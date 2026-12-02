cmake_minimum_required (VERSION 3.15)

if (POLICY CMP0091)
  cmake_policy(SET CMP0091 NEW)
endif()

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

# 1. Меняем имя проекта
project ("update_config_minecraft_pack")

set(BUILD_SHARED_LIBS OFF)

# 2. Меняем имя цели (exe) в add_executable
add_executable (update_config_minecraft_pack WIN32 
    "src/Quest.cpp" 
    "src/Quest.h" 
    "src/Watchdog.h" 
    "src/Watchdog.cpp" 
    "src/resource.h" 
    "src/Quest.rc"
)

# 3. Меняем Quest на update_config_minecraft_pack в свойствах
set_property(TARGET update_config_minecraft_pack PROPERTY CXX_STANDARD 20)

if (MSVC)
  # 4. И здесь тоже
  target_compile_options(update_config_minecraft_pack PRIVATE /source-charset:utf-8 /execution-charset:windows-1251)
  set_property(TARGET update_config_minecraft_pack PROPERTY
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()