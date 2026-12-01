#pragma once
#include <stdexcept>
#include <opencv2/opencv.hpp>

#include "AbsoluteTime.hpp"
#include "Frame.hpp"

// BUFFER OF IMAGES
class FrameBuffer
{
public:
    // CONSTRUCTOR AND DESTRUCTOR
    FrameBuffer();
    ~FrameBuffer();

    // FUNCTIONS
    void push(Frame frame);

    // GETTERS
    bool empty() const noexcept;
    std::size_t size() const noexcept;
    Frame at(std::size_t index) const;
    std::size_t getMaxSize() const noexcept;

    // clear
    // void clear() noexpect;

private:
    static constexpr std::size_t maxSize_ = 10;
    std::size_t size_;
    std::size_t head_;
    std::array<Frame, maxSize_> buffer_;
    mutable std::mutex mutex_;
};