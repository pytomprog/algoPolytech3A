cmake_minimum_required(VERSION 3.5)
project(algoPolytech3A)
set(CMAKE_CXX_STANDARD 20)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui)

include_directories(
    include
    ${OpenCV_INCLUDE_DIRS}
)

set(
    SOURCES
    src/main.cpp
    src/Configuration.cpp
    src/Environnement.cpp
    src/Robot.cpp
	src/AffichageCarte.cpp
	
)

include_directories(${HEADERS})

add_executable(algoPolytech3A ${SOURCES})

target_link_libraries(algoPolytech3A PRIVATE
	${OpenCV_LIBS}
)