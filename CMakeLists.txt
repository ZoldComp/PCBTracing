cmake_minimum_required(VERSION 3.16)
project(PCBTracing VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt packages
find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

# Source files
set(SOURCES
    src/main.cpp
    src/core/application.cpp
    src/ui/mainwindow.cpp
    src/ui/pcbimageview.cpp
    src/ui/componentinfopanel.cpp
    src/opencv/imageprocessor.cpp
    src/opencv/componentdetector.cpp
    src/opencv/featureextractor.cpp
    src/models/component.cpp
    src/models/componentparameters.cpp
)

# Header files
set(HEADERS
    include/core/application.h
    include/ui/mainwindow.h
    include/ui/pcbimageview.h
    include/ui/componentinfopanel.h
    include/opencv/imageprocessor.h
    include/opencv/componentdetector.h
    include/opencv/featureextractor.h
    include/models/component.h
    include/models/componentparameters.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    ${OpenCV_LIBS}
)

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Install rules
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)
