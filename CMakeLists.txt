# CMakeList.txt : CMake project for Magea, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

#DLL files go to .exe directory

project ("Magea")



#add_subdirectory(core)
#add_subdirectory(gui)

# Add source to this project's executable.
add_library (Magea STATIC
	
	#"coresrc/renderer.cpp"
	#"coresrc/common.hpp" "coresrc/common.cpp"
	#"coresrc/renderer.hpp" "coresrc/renderer.cpp"
	
	#"include/object.h"
	#"include/world.h"
	# :(
	#"source/main.cpp"

	"source/world.cpp"

	"source/asset.cpp"
	
	"source/game.cpp"
	 
	"source/developer.cpp"

	"source/engine.cpp"
)
target_include_directories(Magea PUBLIC include)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Magea PROPERTY CXX_STANDARD 20)
endif()

#target_link_libraries(Magea PRIVATE core)

target_link_libraries(Magea
	PUBLIC SDL3::SDL3
	PUBLIC SDL3_mixer::SDL3_mixer
	#PUBLIC core
	PUBLIC MGUI
)

#include_directories(coresrc)

# TODO: Add tests and install targets if needed.
