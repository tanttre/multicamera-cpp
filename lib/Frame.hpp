#pragma once
#include <opencv2/opencv.hpp>

class Frame
{
public:
    // CONSCTURCTORS AND DESTRUCTOR
    Frame();
    Frame(cv::Mat image, int64_t timeStamp = -1);
    ~Frame();

    // SETTERS


    // GETTERS
    cv::Mat getImage() const;
    int64_t getTimeStamp() const;
    bool empty() const noexcept;

private:
    cv::Mat image_;
    int64_t timeStamp_;
};