#include "Frame.hpp"

// CONSCTURCTOR AND DESTRUCTOR
Frame::Frame()
  : image_(),
    timeStamp_(0)
{}

Frame::Frame(cv::Mat image, int64_t timeStamp)
  : image_(image),
    timeStamp_(timeStamp)
{}

Frame::~Frame() = default;

// SETTERS


// GETTERS
cv::Mat Frame::getImage() const 
{ 
    //if (image_.empty())
        //throw std::runtime_error("[Frame::getImage]: Image пустой.\n");
    return image_; 
}

int64_t Frame::getTimeStamp() const 
{
    //if (timeStamp_ == -1)
        //throw std::runtime_error("[Frame::getTimeStamp]: TimeStamp = -1.\n"); 
    return timeStamp_; 
};

bool Frame::empty() const noexcept { return image_.empty() || timeStamp_ == -1; }