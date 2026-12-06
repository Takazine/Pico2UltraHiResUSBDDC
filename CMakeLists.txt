# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

# Compiler Optimization
# Previous RP2350-only options:
# add_compile_options(-Ofast -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -Wall -flto)
add_compile_options(-Ofast -Wall -flto)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================

# set boardtype
# Previous board: set(PICO_BOARD pico2 CACHE STRING "Board type")
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)
include(example_auto_set_url.cmake)

project(Pico1DDC C CXX ASM)

# Use a 6MHz PLL_SYS reference from the 12MHz crystal for both clock families.
# Keep the SDK's initial 125MHz SYSCLK PLL setup valid with the same reference.
add_compile_definitions(
    PLL_SYS_REFDIV=2
    PLL_SYS_VCO_FREQ_HZ=1500000000
    PLL_SYS_POSTDIV1=6
    PLL_SYS_POSTDIV2=2
)

# Use bundled pico‑extras from the repository
add_subdirectory(pico-extras)
set(PICO_EXTRAS_PATH ${CMAKE_CURRENT_SOURCE_DIR}/pico-extras)
include(pico_extras_import.cmake)

option(ENABLE_SRC "Enable the original oversampling SRC pipeline" OFF)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add Source Directory
add_subdirectory(src)

# Compile Definitions
target_compile_definitions(Pico1DDC PRIVATE
    # Previous maximum: AUDIO_FREQ_MAX=192000
    AUDIO_FREQ_MAX=96000

    # ours are zero based, so say so
    PICO_USBDEV_USE_ZERO_BASED_INTERFACES=1

    # need large descriptor
    PICO_USBDEV_MAX_DESCRIPTOR_SIZE=256
    PICO_USBDEV_ISOCHRONOUS_BUFFER_STRIDE_TYPE=3
    # Previous debug option: PICO_USBDEV_ENABLE_DEBUG_TRACE
)

if(ENABLE_SRC)
    target_compile_definitions(Pico1DDC PRIVATE ENABLE_SRC=1)
else()
    target_compile_definitions(Pico1DDC PRIVATE ENABLE_SRC=0)
endif()
