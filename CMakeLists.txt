cmake_minimum_required(VERSION 3.20)

project(Abbasov-cpp-labs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(gts
	Abbasov-cpp-labs.cpp
	GTS.cpp
	GTS.h
	Pipe.cpp
	Pipe.h
	Station.cpp
	Station.h
	Utils.h
)

if(MSVC)
	# исходники в UTF-8: русский текст должен одинаково собираться на всех системах
	target_compile_options(gts PRIVATE /utf-8 /W3)
else()
	target_compile_options(gts PRIVATE -Wall -Wextra)
endif()
