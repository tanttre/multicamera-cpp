#pragma once
#include <string>

class LocalTime
{
public:
    // CONSTRUCTOR AND DESTRUCTOR
    LocalTime();
    ~LocalTime();

    // FUNCTIONS
    int64_t nowMs() const noexcept;
    std::string formatTimeMs(int64_t) const;
    int64_t parseTimeToMs(const std::string&) const;
    std::string formatDurationMs(int64_t) const;

    // NIKITA
    std::string formatDateTimeForPath(int64_t milliseconds) const;
    void reset() noexcept;

private:
    // START POINT
    std::chrono::steady_clock::time_point startTime_;

    static constexpr int64_t MS_PER_HOUR = 3'600'000;
    static constexpr int64_t MS_PER_MIN  = 60'000;
    static constexpr int64_t MS_PER_SEC  = 1'000;
};