#pragma once
#include <vector>
#include <filesystem>

#include "InputSource.hpp"

struct ParserData
{
    InputSource source;
    uint16_t height;
    uint16_t width;
    double fps;
};

class Parser
{
public:
    Parser();
    ~Parser();

    std::vector<ParserData> parse(const std::filesystem::path& path);
};