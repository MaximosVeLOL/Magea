cmake_minimum_required(VERSION 3.10)
project(core)


add_library(core STATIC
	#"common.hpp" #"common.cpp"
	#"renderer.hpp" "renderer.cpp"
	"source/renderer.cpp"
	"source/common.cpp"
	"source/input.cpp"
	"source/audio.cpp"
	"source/math.cpp")

target_include_directories(core PUBLIC include)

target_link_libraries(core PRIVATE SDL3::SDL3)
target_link_libraries(core PRIVATE SDL3_mixer::SDL3_mixer)

