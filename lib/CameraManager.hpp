#pragma once
#include <thread>

#include "Camera.hpp"

#ifndef NEED_SYNCHRONIZATION
#define NEED_SYNCHRONIZATION 1
#endif

#if NEED_SYNCHRONIZATION 
    #include "Synchronization.hpp"
#endif

// CONST VARIABLES
inline constexpr int timeToWaitCorrectData = 1;
inline constexpr std::size_t N = 300;
inline constexpr std::size_t timeToSync = 33;

// THE MAIN MANAGER ALL OF CAMERAS
class CameraManager
{
public:
    // CONSTRUCTOR AND DESTRUCTOR
    CameraManager();
    ~CameraManager();

    // PUBLIC FUNCTIONS
    void addCamera(InputSource inputSource,
                   uint16_t height = 1200, 
                   uint16_t width = 1600, 
                   double fps = 0.0);
                
    void startAllCameras();
    void saveAllCamerasFrames(const std::vector<Frame>& frames);

private:
    // DATA
    std::vector<std::unique_ptr<Camera>> cameras_;
    std::vector<std::thread> threads_;
    //std::optional<std::vector<Frame>> synchronizationFrames_;
    std::size_t lastUid;

    AbsoluteTime clockCameraManager_;
    std::string savePath_;
    
    // SYNCHRONIZATION BEFORE RUN TIME
    #if NEED_SYNCHRONIZATION 
        Synchronization Synchronization_;
    #endif

    // INFO
    std::string sessionPath_;
    std::size_t unsyncedFrames_;
    int64_t startTime_;
    std::size_t iterationCount_;
    std::string infoPath_;

    // PRIVATE FUNCTIONS
    void writeConfiguration() const;
    void writeInfo() const;
};