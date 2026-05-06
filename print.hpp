// print.hpp | Lloyd D. Jones | 2026

#ifndef PRINT_HPP
#define PRINT_HPP

#include <iostream>
#include <string>
#include <string_view>
#include <chrono>
#include <ctime>

struct ANSI
{
    static constexpr const char* RESET          = "\033[0m";
    static constexpr const char* RED            = "\033[31m";
    static constexpr const char* GREEN          = "\033[32m";
    static constexpr const char* YELLOW         = "\033[33m";
    static constexpr const char* BLUE           = "\033[34m";
    static constexpr const char* MAGENTA        = "\033[35m";
    static constexpr const char* CYAN           = "\033[36m";
    static constexpr const char* WHITE          = "\033[37m";
    static constexpr const char* BRIGHT_RED     = "\033[91m";
    static constexpr const char* BRIGHT_GREEN   = "\033[92m";
    static constexpr const char* BRIGHT_YELLOW  = "\033[93m";
    static constexpr const char* BRIGHT_BLUE    = "\033[94m";
    static constexpr const char* BRIGHT_MAGENTA = "\033[95m";
    static constexpr const char* BRIGHT_CYAN    = "\033[96m";
    static constexpr const char* BRIGHT_WHITE   = "\033[97m";
};

namespace PrintClock
{
    inline std::string CLOCK_FORMAT = "%H:%M:%S";

    /* 
     * Funtion to get the current time and format to be used in a print statement.
     *
     * @param out  - The output buffer to store the formatted time string.
     * @param size - The size of the output buffer.
     */ 
    inline void timestamp(char* out, size_t size) noexcept
    {
        const auto now = std::chrono::system_clock::now();
        const std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tm{};

        localtime_s(&tm, &t);
        std::strftime(out, size, CLOCK_FORMAT.c_str(), &tm);
    }
}

class Print 
{
public:
    /*
     * This is the default print function for a basic message. However, all print
     * functions will operate in the same way, just with alternative telemetry.
     * The only function that operates differently is the fatal function, which will
     * terminate the program immediately after printing the error message.
     *
     * @param message - The message to print.
     */
    void message(std::string_view message) noexcept
    {
        PrintClock::timestamp(time_buf, sizeof(time_buf));
        std::cout 
            << ANSI::WHITE 
            << '[' << time_buf << ']' 
            << ' '
            << "SYS |"
            << ' '
            << message 
            << ANSI::RESET 
            << '\n';
        std::cout.flush();
    }

    void info(std::string_view message) noexcept
    {
        PrintClock::timestamp(time_buf, sizeof(time_buf));
        std::cout 
            << ANSI::GREEN 
            << '[' << time_buf << ']' 
            << ' '
            << "INF |"
            << ' '
            << message 
            << ANSI::RESET 
            << '\n';
        std::cout.flush(); 
    }

    void debug(std::string_view message) noexcept
    {
        PrintClock::timestamp(time_buf, sizeof(time_buf));
        std::cout 
            << ANSI::BLUE 
            << '[' << time_buf << ']' 
            << ' '
            << "BUG |"
            << ' '
            << message 
            << ANSI::RESET 
            << '\n';
        std::cout.flush();
    }

    void warning(std::string_view message) noexcept
    {
        PrintClock::timestamp(time_buf, sizeof(time_buf));
        std::cout 
            << ANSI::YELLOW 
            << '[' << time_buf << ']' 
            << ' '
            << "WRN |"
            << ' '
            << message 
            << ANSI::RESET 
            << '\n';
        std::cout.flush();
    }

    void error(std::string_view message) noexcept
    {
        PrintClock::timestamp(time_buf, sizeof(time_buf));
        std::cout 
            << ANSI::RED 
            << '[' << time_buf << ']' 
            << ' '
            << "ERR |"
            << ' '
            << message 
            << ANSI::RESET 
            << '\n';
        std::cout.flush();
    }

    void fatal(std::string_view message) noexcept
    {
        PrintClock::timestamp(time_buf, sizeof(time_buf));
        std::cout 
            << ANSI::RED 
            << '[' << time_buf << ']' 
            << ' '
            << "FAT |"
            << ' '
            << message 
            << ANSI::RESET 
            << '\n';
        std::cout.flush();
        std::exit(EXIT_FAILURE); // Terminate the program immediately
    }

private:
    char time_buf[9]; // HH:MM:SS

};

inline Print print; // Global instance of the Print class

#endif // PRINT_HPP

