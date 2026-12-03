// log_throttle.h
//  Variable space used for throttling log message so output is actually
//  legigible. Part of modifications for FAST-LIVO2 repo for own use.
//  
//  Contact:        wu.kevi@northeastern.edu
//  Last Updated:   December 02, 2026
#pragma once
#include <chrono>

// True at most once per period_s seconds for given time_point
inline bool throttle_ok(std::chrono::steady_clock::time_point &last, 
                        double period_s)
{
    auto now = std::chrono::steady_clock::now();
    if (std::chrono::duration<double>(now - last).count() < period_s) {
        return false;
    }
    // else
    last = now;
    return true;
}

// User-configured periods: < 0 = never, 0 = every time, > 0 = throttle
inline bool should_print(double period_s,
                         std::chrono::steady_clock::time_point &last) 
{
    if (period_s < 0) return false;
    if (period_s == 0) return true;
    return throttle_ok(last, period_s);
}