#include "InputSource.hpp"

#include <stdexcept>
#include <utility>

InputSource::InputSource(std::variant<std::size_t, std::filesystem::path> data)
    : data_(std::move(data))
{}

InputSource::~InputSource() = default;

bool InputSource::isCamera() const
{
    return std::holds_alternative<std::size_t>(data_);
}

bool InputSource::isVideo() const
{
    return std::holds_alternative<std::filesystem::path>(data_);
}

std::size_t InputSource::getCameraId() const
{
    if (const std::size_t* cameraId = std::get_if<std::size_t>(&data_))
        return *cameraId;

    throw std::invalid_argument("[InputSource::getCameraId]: источник не камера");
}

const std::filesystem::path& InputSource::getVideoPath() const
{
    if (const std::filesystem::path* videoPath = std::get_if<std::filesystem::path>(&data_))
        return *videoPath;

    throw std::invalid_argument("[InputSource::getVideoPath]: источник не видео");
}

std::string InputSource::getName() const
{
    if (const std::size_t* cameraId = std::get_if<std::size_t>(&data_))
        return "camera id = " + std::to_string(*cameraId);

    if (const std::filesystem::path* videoPath = std::get_if<std::filesystem::path>(&data_))
        return "video " + videoPath->filename().string();

    throw std::invalid_argument("[InputSource::getName]: ошибка невозможно определить тип");
}