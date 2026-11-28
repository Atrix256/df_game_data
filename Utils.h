#pragma once

#include <functional>

#define AT_EXIT(func) AtExit atExit##__LINE__([&](){ func; })

struct AtExit
{
    AtExit(std::function<void()> func) : m_func(func) {}
    ~AtExit() { m_func(); }
    std::function<void()> m_func;
};

// Returns false if it wanted to write the file but was unable to
bool WriteFileIfDifferent(const char* fileName, const char* data, size_t size);
