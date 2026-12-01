#include <filesystem>
#include <fstream>

#include "CameraManager.hpp"

// CONSTRUCTOR AND DESTRUCTOR
CameraManager::CameraManager()
  : lastUid(0),
    savePath_("/Users/mac/CV/PROJECT_1.2/captured"),
    unsyncedFrames_(0),
    startTime_(0),
    iterationCount_(0),
    infoPath_("/Users/mac/CV/PROJECT_1.2/info") {}

CameraManager::~CameraManager() = default;

// PUBLIC FUNCTIONS
void CameraManager::addCamera(InputSource inputSource,
                              uint16_t height,
                              uint16_t width,
                              double fps)
{
    auto camera = std::make_unique<Camera>(std::move(inputSource), height, width, fps);
    camera->setUid(++lastUid);
    
    cameras_.emplace_back(std::move(camera));
}

void CameraManager::startAllCameras()
{
    // START
    if (cameras_.empty())
        throw std::runtime_error("[CameraManager::startAllCameras]: ни одна камера не подключена!\n");
        
    for (auto& camera : cameras_)
    {
        threads_.emplace_back([cameraPtr = camera.get()]()
        {
            cameraPtr->callRun();
        });
    }

    for (auto& camera : cameras_)
        camera->signalStart();

    // WRITE AND START INFORMATION
    startTime_ = clockCameraManager_.nowMs();
    sessionPath_ = infoPath_ + "/" + clockCameraManager_.formatDateTimeForPath(startTime_);
    std::filesystem::create_directories(sessionPath_);
    writeConfiguration();
        
    std::cout << "[CameraManager::startAllCameras]: все камеры успешно стартовали.\n";

    // START RECORDING
    while (true)
    {
        bool allCamerasHaveFrames = true;

        for (auto& camera : cameras_)
        {
            if (!camera->hasFrame())
            {
                allCamerasHaveFrames = false;
                break;
            }
        }

        if (!allCamerasHaveFrames)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(timeToWaitCorrectData));
            continue;
        }

        // MINIMUM FRAME STAMP FROM ALL CAMERAS
        int64_t minTime = INT64_MAX;

        for (auto& camera : cameras_)
            minTime = std::min(minTime, camera->getLatestTimeStamp());

        // SYNС
        std::vector<Frame> syncedFrames;
        bool allFramesReady = true;

        for (auto& camera : cameras_)
        {  
            try
            {
                Frame frame = camera->getFrameClosestTo(minTime);
                int64_t different = std::llabs(frame.getTimeStamp() - minTime);

                if (different > timeToSync)
                {
                    allFramesReady = false;
                    std::cerr << "[CameraManager::startAllCameras]: "
                            << "cameraUid = " << camera->getCameraUid()
                            << " не синхронизирована"
                            << " | minTime = " << minTime
                            << " | frameTime = " << frame.getTimeStamp()
                            << " | diff = " << different << " ms"
                            << " | limit = " << timeToSync << " ms"
                            << '\n';
                }

                syncedFrames.push_back(frame);
            }
            catch (const std::runtime_error& exception)
            {
                allFramesReady = false;
                std::cerr << "[CameraManager::startAllCamera]: "
                        << "cameraUid = " << camera->getCameraUid()
                        << " невозможно получить синхронизированный кадр: "
                        << exception.what()
                        << '\n';
            }
        }

        if (!allFramesReady)
        {
            ++unsyncedFrames_;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            std::cerr << "[CameraManager::startAllCameras]: кадры не сихнронизированы!\n";
            continue;
        }

        for (std::size_t i = 0; i < syncedFrames.size(); ++i)
            if (!syncedFrames[i].empty())
                cv::imshow("CameraUid: " + std::to_string(cameras_[i]->getCameraUid()), syncedFrames[i].getImage());

        int key = cv::waitKey(1);

        // WRITE INFO
        ++iterationCount_;
        if (iterationCount_ % N == 0)
            writeInfo();

        if (key == 27) // ESC
        {
            for (auto& camera : cameras_)
                camera->stop();
            break;
        }

        if (key == 83 || key == 115) // s, S
        {
            saveAllCamerasFrames(syncedFrames);
        }
    }

    writeInfo();

    for (auto& thread : threads_)
        if (thread.joinable())
            thread.join();
}

void CameraManager::saveAllCamerasFrames(const std::vector<Frame>& synchedFrames)
{
    if (synchedFrames.size() != cameras_.size())
    {
         std::cerr << "[CameraManager::saveAllCamerasFrames]: "
                   << "количество кадров не совпадает с количеством камер: "
                   << "frames = " << synchedFrames.size()
                   << ", cameras = " << cameras_.size()
                   << '\n';
        return;
    }

    std::filesystem::path sessionSavePath
    {
        std::filesystem::path(savePath_) 
        /
        clockCameraManager_.formatDateTimeForPath(startTime_)
    };

    std::filesystem::create_directories(sessionSavePath);

    for (std::size_t i = 0; i < synchedFrames.size(); ++i)
    {
        const std::size_t cameraUid = cameras_[i]->getCameraUid();
        const int64_t saveTime = synchedFrames[i].getTimeStamp();
        const cv::Mat& frame = synchedFrames[i].getImage();

        if (frame.empty())
        {
            std::cerr << "[CameraManager::saveAllCamerasFrames]: "
                      << "cameraUid = " << cameraUid
                      << " кадр пустой для сохранения.\n";
            continue;
        }

        std::filesystem::path filePath
        {
            sessionSavePath 
            /
            ( 
                "cameraUid_" + std::to_string(cameraUid) 
                + "_" + std::to_string(saveTime) + ".png" 
            )
        };

        if (cv::imwrite(filePath.string(), frame))
        {
            std::cout << "[CameraManager::saveAllCamerasFrames]: "
                      << "cameraUid = " << cameraUid
                      << " сохранила кадр: " << filePath << std::endl;
            continue;
        }

        std::cerr << "[CameraManager::saveAllCamerasFrames]: "
                  << "cameraUid = " << cameraUid
                  << " не удалось сохранить кадр: " << filePath << std::endl;
    }
}

// PRIVATE FUNCTION
void CameraManager::writeConfiguration() const
{
    std::string configurationFilePath = sessionPath_ + "/configuration.txt";
    std::ofstream configurationFile(configurationFilePath, std::ios::trunc);

    if (!configurationFile.is_open())
    {
        std::cerr << "[CameraManager::writeConfiguration]: не удалось открыть файл: " << configurationFilePath << '\n';
        return;
    }

    // CAMERA MANAGER
    configurationFile << "[CameraManager]\n";
    configurationFile << "  savePath=" << savePath_ << "\n";
    configurationFile << "  infoPath=" << infoPath_ << "\n";
    configurationFile << "  cameras=" << cameras_.size() << "\n";
    configurationFile << "  lastUid=" << lastUid << "\n";
    configurationFile << "  N=" << N << "\n";
    configurationFile << "  timeToWaitCorrectData=" << timeToWaitCorrectData << "\n";
#if NEED_SYNCHRONIZATION
    configurationFile << "  synchronization=enabled\n";
#else
    configurationFile << "  synchronization=disabled\n";
#endif
    configurationFile << "\n";

    // CAMERAS
    for (const auto& camera : cameras_)
    {
        configurationFile << "[CAMERA uid=" << camera->getCameraUid() << "]\n";
        configurationFile << "  name=" << camera->getName() << "\n";
        configurationFile << "  resolution=" << camera->getWidth() << "x" << camera->getHeight() << "\n";
        configurationFile << "  fps=" << camera->getFps() << "\n";
        configurationFile << "  showFPS=" << (camera->getShowFPS() ? "true" : "false") << "\n";
        configurationFile << "  bufferMaxSize=" << camera->getBufferMaxSize() << "\n";
        configurationFile << "  timeForWaitRead=" << timeForWaitRead << "\n";
        configurationFile << "  timeForWaitEmpty=" << timeForWaitEmpty << "\n";
        configurationFile << "\n";
    }

    configurationFile.close();

    // CREATE info.txt WITH REFERENCE TO configuration.txt
    std::string runtimeFilePath = sessionPath_ + "/info.txt";
    std::ofstream infoFile(runtimeFilePath, std::ios::trunc);

    if (!infoFile.is_open())
    {
        std::cerr << "[CameraManager::writeHeader]: не удалось открыть файл: " << runtimeFilePath << '\n';
        return;
    }

    infoFile << "Исходная конфигурация: " << configurationFilePath << "\n\n";
}

void CameraManager::writeInfo() const
{
    std::filesystem::create_directories(infoPath_);

    std::string filePath = sessionPath_ + "/info.txt";
    std::ofstream file(filePath, std::ios::app);

    if (!file.is_open())
    {
        std::cerr << "[CameraManager::writeInfo]: не удалось открыть файл: " << filePath << '\n';
        return;
    }

    int64_t now = clockCameraManager_.nowMs();
    int64_t uptime = now - startTime_;

    std::size_t totalFrames = 0;
    for (const auto& camera : cameras_)
        totalFrames += camera->getFrameCount();

    file << "=== iteration: " << iterationCount_
         << " | uptime: " << clockCameraManager_.formatDurationMs(uptime) << " ===\n";

    file << "[CameraManager]"
         << " cameras=" << cameras_.size()
         << " | unsynced=" << unsyncedFrames_
         << " | total_frames=" << totalFrames
         << "\n";

    for (const auto& camera : cameras_)
    {
        int64_t camUptime = now - camera->getStartTime();
        double avgFps = camUptime > 0 ? (camera->getFrameCount() * 1000.0) / camUptime : 0.0;

        file << "[Camera uid=" << camera->getCameraUid() << "]"
             << " running=" << (camera->getStatusRunning() ? "yes" : "no")
             << " | frames=" << camera->getFrameCount()
             << " | dropped=" << camera->getDroppedFrames()
             << " | avg_fps=" << std::fixed << std::setprecision(2) << avgFps
             << " | buffer=" << camera->getBufferSize()
             << "\n";
    }

    file << "\n";
}