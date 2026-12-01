#include <chrono>
#include <iomanip>

#include "AbsoluteTime.hpp"

// CONSTRUCTOR AND DESTRUCTOR
AbsoluteTime::AbsoluteTime() {}
AbsoluteTime::~AbsoluteTime() {}

// FUNCTIONS
int64_t AbsoluteTime::nowMs() const noexcept
{
    // Возвращает текущее время в миллисекундах с начала эпохи.
    return  std::chrono::duration_cast<std::chrono::milliseconds>
            (
                std::chrono::system_clock::now().time_since_epoch()
            ).count();
}

std::string AbsoluteTime::formatTimeMs(int64_t milliseconds_) const
{
    // Преобразует миллисекунды в формат HH:MM:SS.mmm.
    if (milliseconds_ < 0)
        throw std::invalid_argument("AbsoluteTime::formatTimeMs: миллисекундны не могут быть отрицательными!");

    int64_t milliseconds = milliseconds_;
    int64_t hours        = milliseconds / MS_PER_HOUR;  milliseconds -= hours * MS_PER_HOUR;
    int64_t minutes      = milliseconds / MS_PER_MIN;   milliseconds -= minutes * MS_PER_MIN;
    int64_t seconds      = milliseconds / MS_PER_SEC;   milliseconds -= seconds * MS_PER_SEC;
    std::string result(12, '\0');

    result[0]  = '0' + (hours / 10);
    result[1]  = '0' + (hours % 10);
    result[2]  = ':';
    result[3]  = '0' + (minutes / 10);
    result[4]  = '0' + (minutes % 10);
    result[5]  = ':';
    result[6]  = '0' + (seconds / 10);
    result[7]  = '0' + (seconds % 10);
    result[8]  = '.';
    result[9]  = '0' + (milliseconds / 100);
    result[10] = '0' + ((milliseconds / 10) % 10);
    result[11] = '0' + (milliseconds % 10);

    return result;
}

int64_t AbsoluteTime::parseTimeToMs(const std::string& timeString) const
{
    // Обратное преобразование 'HH:MM:SS.mmm' → миллисекунды.
    if (timeString.size() != 12)
        throw std::invalid_argument("AbsoluteTime::parseTimeToMs: трока времени должна быть ровно 12 символов в формате: HH:MM:SS.mmm");
    
    if (timeString[2] != ':' || timeString[5] != ':' || timeString[8] != '.')
        throw std::invalid_argument("AbsoluteTime::parseTimeToMs: неверно разделено время: формат должен быть в виде: HH:MM:SS.mmm");
    
    if (!std::isdigit(timeString[0]) || !std::isdigit(timeString[1]) ||
        !std::isdigit(timeString[3]) || !std::isdigit(timeString[4]) ||
        !std::isdigit(timeString[6]) || !std::isdigit(timeString[7]) ||
        !std::isdigit(timeString[9]) || !std::isdigit(timeString[10]) ||
        !std::isdigit(timeString[11]))
    {
        throw std::invalid_argument("AbsoluteTime::parseTimeToMs: все позиции цифр должны содержать только цифры.");
    }

    int64_t hours = (timeString[0] - '0') * 10 + (timeString[1] - '0');
    int64_t minutes = (timeString[3] - '0') * 10 + (timeString[4] - '0');
    int64_t seconds = (timeString[6] - '0') * 10 + (timeString[7] - '0');
    int64_t milliseconds = (timeString[9] - '0') * 100 + (timeString[10] - '0') * 10 + (timeString[11] - '0');

    return (hours * MS_PER_HOUR) + (minutes * MS_PER_MIN) + (seconds * MS_PER_SEC) + (milliseconds);
}

std::string AbsoluteTime::formatDurationMs(int64_t milliseconds_) const
{
    // Короткий формат длительности.
    if (milliseconds_ < 0)
        throw std::invalid_argument("AbsoluteTime::formatDurationMs: миллисекундны не могут быть отрицательными!");
    
    int64_t minutes = milliseconds_ / MS_PER_MIN;
    int64_t seconds = (milliseconds_ % MS_PER_MIN) / MS_PER_SEC;
    int64_t milliseconds = milliseconds_ % MS_PER_SEC;
    std::string result(9, '\0');

    result[0] = '0' + minutes / 10;
    result[1] = '0' + minutes % 10;
    result[2] = ':';
    result[3] = '0' + seconds / 10;
    result[4] = '0' + seconds % 10;
    result[5] = '.';
    result[6] = '0' + milliseconds / 100;
    result[7] = '0' + (milliseconds / 10 % 10);
    result[8] = '0' + milliseconds % 10;

    return result;
}

// NIKITA
std::string AbsoluteTime::formatDateTimeForPath(int64_t milliseconds) const
{
    if (milliseconds < 0)
        throw std::invalid_argument("AbsoluteTime::formatDateTimeForPath: миллисекунды не могут быть отрицательными!");

    std::time_t time = static_cast<std::time_t>(milliseconds / 1000);
    std::tm localTm{};

    if (localtime_r(&time, &localTm) == nullptr)
        throw std::runtime_error("AbsoluteTime::formatDateTimeForPath: localtime_r вернул null");

    std::ostringstream oss;
    oss << std::put_time(&localTm, "%Y-%m-%d_%H-%M-%S");
    return oss.str();
}
