#pragma once
#include <variant>
#include <filesystem>
#include <string>

class InputSource
{
public:
    // CONSTRUCTOR AND DESTRUCTOR
    InputSource(std::variant<std::size_t, std::filesystem::path> data);
    ~InputSource();

    // METHODS
    bool isCamera() const;
    bool isVideo() const;

    // GETTERS
    std::size_t getCameraId() const;
    const std::filesystem::path& getVideoPath() const;
    std::string getName() const;

private:
    std::variant<std::size_t, std::filesystem::path> data_;
};