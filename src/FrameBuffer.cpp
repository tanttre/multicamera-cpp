#include "FrameBuffer.hpp"

// CONSTRUCTOR AND DESTRUCTOR
FrameBuffer::FrameBuffer()
  : size_(0),
    head_(0)
{}

FrameBuffer::~FrameBuffer() = default;

// FUNCTIONS
void FrameBuffer::push(Frame frame)
{
    std::lock_guard<std::mutex> lock(mutex_);

    head_ = (head_ + 1) % maxSize_;
    buffer_[head_] = std::move(frame);

    if (size_ < maxSize_)
        ++size_;
}

// GETTERS
bool FrameBuffer::empty() const noexcept 
{
    std::lock_guard<std::mutex> lock(mutex_);
    return size_ == 0; 
}

std::size_t FrameBuffer::size() const noexcept 
{ 
    std::lock_guard<std::mutex> lock(mutex_);
    return size_; 
}

Frame FrameBuffer::at(std::size_t index) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (index >= size_)
        throw std::out_of_range("[FrameBuffer::at]: индекс вне диапазона");

    return buffer_[(head_ + maxSize_ - index) % maxSize_];
}

std::size_t FrameBuffer::getMaxSize() const noexcept { return maxSize_; }