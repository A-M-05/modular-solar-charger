# ESP-IDF project for the MPPT firmware (its code lives in main/).
# Build from VS Code with this "firmware" folder open, or: idf.py set-target esp32h4 && idf.py build flash monitor
cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(solar_mppt)
