cmake_minimum_required(VERSION 3.0)
project(SMS)

# set(CMAKE_SYSTEM_NAME Android)
# set(CMAKE_SYSTEM_PROCESSOR arm)
# set(tool_root /home/hitmoon/arm-linux-androideabi-4.8)
# set(CMAKE_SYSROOT ${tool_root}/sysroot)

# set(CMAKE_C_COMPILER ${tool_root}/bin/arm-linux-androideabi-gcc)
# set(CMAKE_CXX_COMPILER ${tool_root}/bin/arm-linux-androideabi-g++)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -std=c99")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -std=c99 -Wall")

# Library source files (exclude main.c as it's for the executable)
set(LIB_SOURCE_FILES SMS.c utf.c)
set(LIB_HEADER_FILES SMS.h alphabet.h utf.h)

# Build shared library
add_library(sms_pdu SHARED ${LIB_SOURCE_FILES})

# Build test executable
add_executable(sms_test main.c)
target_link_libraries(sms_test sms_pdu)

