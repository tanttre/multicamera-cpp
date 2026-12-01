#include <thread>
#include <chrono>

#include "Camera.hpp"

// CONSTRUCTOR AND DESTRUCTOR
Camera::Camera(InputSource inputSource,
               uint16_t height,
               uint16_t width,
               double fps)
    : inputSource_(std::move(inputSource)),
      name_(inputSource_.getName()),
      height_(height),
      width_(width),
      uid_(0),
      fps_(fps),
      running_(false),
      readyToStart_(false),
      showFPS_(false),
      countFrames_(0),
      droppedFrames_(0),
      startTime_(0)
{
    // IF SOURCE IS CAMERA
    if (inputSource_.isCamera())
    {
        if (!capture_.open(inputSource_.getCameraId()))
            throw std::runtime_error
                  (
                    "[Camera::Camera]: не удалось открыть камеру: " 
                    + std::to_string(inputSource_.getCameraId())
                  );
    }
    // IF SOURCE IS PATH TO THE VIDEO
    else if (inputSource_.isVideo())
    {
        if (!capture_.open(inputSource_.getVideoPath().string()))
            throw std::runtime_error
                  (
                    "[Camera::Camera]: не удалось открыть видео: " 
                    + inputSource_.getVideoPath().string()
                  );
    }
    // ELSE EVERYTHING ELSE
    else
    {
        throw std::runtime_error
              (
                "[Camera::Camera]: неизвестный тип источника: " 
                + name_
              );
    }

    // SET AND CHECK ESSENTIALS
    if (!capture_.set(cv::CAP_PROP_FRAME_WIDTH, width_))
    {
        std::cerr << "[Camera::Camera]: " << name_
                  << ": не удалось запросить width = " << width_ << '\n';
    }

    if (!capture_.set(cv::CAP_PROP_FRAME_HEIGHT, height_))
    {
        std::cerr << "[Camera::Camera]: " << name_
                  << ": не удалось запросить height = " << height_ << '\n';
    }

    // CHECK FPS
    if (!capture_.set(cv::CAP_PROP_FPS, fps_))
    {
        std::cerr << "[Camera::Camera]: " << name_
                  << ": не удалось запросить fps = " << fps_ << '\n';
    }

    double fpsCheck = capture_.get(cv::CAP_PROP_FPS);

    if (fpsCheck <= 1e-3)
    {

        std::cerr << "[Camera::Camera]: " << name_
                  << ": источник не поддерживает получение FPS.\n";
        std::cerr << "[Camera::Camera]: " << name_
                  << ": стандартное значение fps = 15\n";

        fps_ = 15.0;
    }
    else
    {
        fps_ = fpsCheck;
    }

    // OUTPUT THE INFORMATION
    std::cerr << "[Camera::Camera]: " << name_
            << ": запрошено: width = " << width_
            << ", height = " << height_
            << ", fps = " << fps_
            << '\n';

    std::cerr << "[Camera::Camera]: " << name_
            << ": реально установлено: width = "
            << capture_.get(cv::CAP_PROP_FRAME_WIDTH)
            << ", height = "
            << capture_.get(cv::CAP_PROP_FRAME_HEIGHT)
            << ", fps = "
            << capture_.get(cv::CAP_PROP_FPS)
            << '\n';
}

Camera::~Camera() = default;

// PUBLIC FUNCTIONS
void Camera::start() { running_.store(true); }
void Camera::stop() { running_.store(false); }
void Camera::callRun() { run(); }

// SETTERS
void Camera::setUid(std::size_t uid) { this->uid_ = uid; }

void Camera::signalStart()
{
    start();
    readyToStart_.store(true);
}

// GETTERS
std::size_t Camera::getCameraId() const { return inputSource_.getCameraId(); }
std::size_t Camera::getCameraUid() const { return uid_; }
bool Camera::getStatusRunning() const { return running_.load(); }
uint16_t Camera::getHeight() const { return height_; }
uint16_t Camera::getWidth() const { return width_; }
double Camera::getFps() const { return fps_; }

// GETTERS FOR INFO
std::size_t Camera::getDroppedFrames() const { return droppedFrames_; }
std::size_t Camera::getFrameCount() const { return countFrames_; }
int64_t Camera::getStartTime() const { return startTime_; }
std::string Camera::getName() const { return name_; }
std::size_t Camera::getBufferSize() const { return frameBuffer_.size(); }
std::size_t Camera::getBufferMaxSize() const { return frameBuffer_.getMaxSize(); }
bool Camera::getShowFPS() const { return showFPS_; }

// GETTERS FROM BUFFER
bool Camera::hasFrame() const { return !frameBuffer_.empty(); }
cv::Mat Camera::getLatestFrame() const { return frameBuffer_.at(0).getImage(); }
int64_t Camera::getLatestTimeStamp() const { return frameBuffer_.at(0).getTimeStamp(); }

Frame Camera::getFrameClosestTo(int64_t timeStamp) const 
{
    std::size_t count = frameBuffer_.size();
    if (count == 0)
        throw std::runtime_error("[Camera::getFrameClosestTo]: буфер пустой.\n");

    Frame bestResult = frameBuffer_.at(0);
    int64_t bestDifferent = std::llabs(bestResult.getTimeStamp() - timeStamp); 

    for (std::size_t i = 1; i < count; ++i)
    {
        auto candidate = frameBuffer_.at(i);
        int64_t different = std::llabs(candidate.getTimeStamp() - timeStamp);

        if (different < bestDifferent)
        {
            bestResult = candidate;
            bestDifferent = different;
        }
    }

    return bestResult;
}

// DEBUG
void Camera::getAllInformation() const
{
    
}


// PRIVATE FUNCTIONS
void Camera::run()
{
    while (!readyToStart_.load())
        std::this_thread::yield();

    localClock_.reset(); 

    if (!running_.load())
        throw std::runtime_error("[Camera::run]: " + name_ + ": uid = " + std::to_string(uid_) + " не запущена.\n");

    std::chrono::duration<double, std::milli> frameTime(1000.0 / fps_);

    // FPS
    std::size_t frameCount = 0;
    auto lastTime = std::chrono::steady_clock::now();

    // START
    while (running_.load())
    {
        auto frameStart = std::chrono::steady_clock::now();

        cv::Mat oneFrame;

        // CHECK FOR READ FRAMES
        if (!capture_.read(oneFrame))
        {
            std::cerr << "[Camera::run]: " + name_
                      << ": uid = " + std::to_string(uid_)
                      << " кадр не был получен.\n";
            ++droppedFrames_;

            if (inputSource_.isVideo())
            {
                running_.store(false);
                break;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(timeForWaitRead));
            continue;
        }

        // CHECK FOR EMPTY FRAME
        if (oneFrame.empty())
        {
            std::cerr << "[Camera::run]: " + name_ + ": uid = " + std::to_string(uid_) + " нет кадра.\n";
            ++droppedFrames_;

            if (inputSource_.isVideo())
            {
                running_.store(false);
                break;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(timeForWaitEmpty));
            continue;
        }

        // PUSH FRAME TO THE BUFFER AND PLUS ONE TO COUNTER; SET START TIME
        int64_t now = localClock_.nowMs();

        frameBuffer_.push(Frame(std::move(oneFrame), now));
        ++countFrames_;

        if (startTime_ == 0)
            startTime_ = now;

        // FPS
        frameCount++;
        auto nowS = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = nowS - lastTime;
    
        if (elapsed.count() >= 1.0)
        {
            double realFPS_ = frameCount / elapsed.count();

            std::cout << "[INFO] CameraUid: " << uid_
                      << " | FPS: " << std::fixed << std::setprecision(2)
                      << realFPS_ << std::endl;

            frameCount = 0;
            lastTime = nowS;
        }

        // LIMIT VIDEO READING SPEED TO VIDEO FPS
        if (inputSource_.isVideo())
        {
            auto frameEnd = std::chrono::steady_clock::now();
            auto frameElapsed = frameEnd - frameStart;

            if (frameElapsed < frameTime)
                std::this_thread::sleep_for(frameTime - frameElapsed);
        }
    }
}
