cmake_minimum_required(VERSION 3.14)
project(CV_PROJECT_V1.2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(OpenCV REQUIRED)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

set(SOURCES_MAIN
    src/InputSource.cpp
    src/Frame.cpp
    src/Camera.cpp
    src/CameraManager.cpp
    src/Synchronization.cpp
    src/FrameBuffer.cpp
    src/AbsoluteTime.cpp
    src/LocalTime.cpp
)

add_executable(${PROJECT_NAME} 
    src/main.cpp
    ${SOURCES_MAIN})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/lib
    ${PROJECT_SOURCE_DIR}/add
)

# OPENCV
target_link_libraries(${PROJECT_NAME} ${OpenCV_LIBS})

# TEST CAMERA
add_executable(TEST_CAMERA 
    tests/testCamera.cpp
    ${SOURCES_MAIN})

target_include_directories(TEST_CAMERA PRIVATE
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/lib
    ${PROJECT_SOURCE_DIR}/add
)

target_link_libraries(TEST_CAMERA ${OpenCV_LIBS})

set_target_properties(TEST_CAMERA PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

# TEST VIDEO
add_executable(TEST_VIDEO 
    tests/testVideo.cpp    
    ${SOURCES_MAIN}
)

target_include_directories(TEST_VIDEO PRIVATE
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/lib
    ${PROJECT_SOURCE_DIR}/add
)

target_link_libraries(TEST_VIDEO ${OpenCV_LIBS})

set_target_properties(TEST_VIDEO PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
