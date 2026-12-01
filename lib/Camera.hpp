#pragma once
#include <string>
#include <filesystem>
#include <opencv2/opencv.hpp>

#include "Frame.hpp"
#include "InputSource.hpp"
#include "FrameBuffer.hpp"
#include "LocalTime.hpp"

// CONST VARIABLES
inline constexpr int timeForWaitRead = 1;
inline constexpr int timeForWaitEmpty = 1;

// MAIN CLASS OF ONE CAMERA
class Camera
{
public:
    // CONSTRUCTOR AND DESTRUCTOR
    Camera(InputSource inputSource,
           uint16_t height = 1200, 
           uint16_t width = 1600, 
           double fps = 0.0);
    ~Camera();

    // PUBLIC FUNCTION
    void start();
    void stop();
    void callRun();

    // SETTERS
    void setUid(std::size_t uid);
    void signalStart();

    // GETTERS
    std::size_t getCameraId() const;
    std::size_t getCameraUid() const;
    bool getStatusRunning() const;
    uint16_t getHeight() const;
    uint16_t getWidth() const;
    double getFps() const;

    // GETTERS FOR INFO
    std::size_t getDroppedFrames() const;
    std::size_t getFrameCount() const;
    int64_t getStartTime() const;
    std::string getName() const;
    std::size_t getBufferSize() const;
    std::size_t getBufferMaxSize() const;
    bool getShowFPS() const;

    // GETTERS FROM BUFFER
    bool hasFrame() const;
    cv::Mat getLatestFrame() const;
    int64_t getLatestTimeStamp() const;
    Frame getFrameClosestTo(int64_t timeStamp) const;

    // DEGUB
    void getAllInformation() const;

private:
    // PRIVATE FUNCTION
    void run();

    // DATA
    InputSource inputSource_;
    cv::VideoCapture capture_;
    FrameBuffer frameBuffer_;
    LocalTime localClock_;
   
    std::string name_;
    uint16_t height_;
    uint16_t width_;
    std::size_t uid_;
    double fps_;
    bool showFPS_;
    std::atomic<bool> running_;
    std::atomic<bool> readyToStart_;

    // INFO
    std::size_t countFrames_;
    std::size_t droppedFrames_;
    int64_t startTime_;
};