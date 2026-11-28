#pragma once

// using HashType = DWORD32;
using HashType = DWORD64;

struct HashTuple {
    HashType crc32;
    HashType crc64;

    bool operator==(const HashTuple& other) const noexcept
    {
        return (other.crc32 == crc32) || (other.crc64 == crc64);
    }

    explicit operator bool() const noexcept
    {
        return crc32 != 0 || crc64 != 0;
    }

    explicit operator HashType() const noexcept
    {
        return crc32 ? crc32 : crc64;
    }
};

struct TexEntry {
    std::vector<BYTE> data{};
    HashType crc_hash = 0; // hash value
    std::string ext{};
};

struct TextureFileStruct {
    std::vector<BYTE> data{};
    HashType crc_hash = 0; // hash value
};

// Debug output goes to the console and to gMod.log beside the DLL; dll_main.cpp opens the file and flushes it every second.
inline FILE* gmod_log_file = nullptr;
inline std::mutex gmod_log_mutex;
inline bool gmod_log_dirty = false;

inline void GModLog([[maybe_unused]] FILE* console, [[maybe_unused]] const char* format, [[maybe_unused]] va_list args)
{
#ifdef _DEBUG
    va_list console_args;
    va_copy(console_args, args);
    vfprintf(console, format, console_args);
    va_end(console_args);
    std::lock_guard lock(gmod_log_mutex);
    if (gmod_log_file) {
        vfprintf(gmod_log_file, format, args);
        gmod_log_dirty = true;
    }
#endif
}

inline void Message([[maybe_unused]] const char* format, ...)
{
#ifdef _DEBUG
    // const HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    //[[maybe_unused]] const auto success = SetConsoleTextAttribute(hConsole, 0); // white
    va_list args;
    va_start(args, format);
    GModLog(stdout, format, args);
    va_end(args);
#endif
}

inline void Info([[maybe_unused]] const char* format, ...)
{
#ifdef _DEBUG
    // const HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    //[[maybe_unused]] const auto success = SetConsoleTextAttribute(hConsole, 0); // white
    va_list args;
    va_start(args, format);
    GModLog(stdout, format, args);
    va_end(args);
#endif
}

inline void Warning([[maybe_unused]] const char* format, ...)
{
#ifdef _DEBUG
    const HANDLE hConsole = GetStdHandle(STD_ERROR_HANDLE);
    [[maybe_unused]] const auto success = SetConsoleTextAttribute(hConsole, 6); // yellow
    va_list args;
    va_start(args, format);
    GModLog(stderr, format, args);
    va_end(args);
#endif
}
