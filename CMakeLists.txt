cmake_minimum_required(VERSION 3.24)
project(SonicCDRecomp VERSION 0.0.10 LANGUAGES C CXX)
include("${CMAKE_CURRENT_SOURCE_DIR}/external/segacdrecomp/external/segagenesisrecomp/cmake/GenesisTitle.cmake")
genesisrecomp_add_title(MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/title.json")
