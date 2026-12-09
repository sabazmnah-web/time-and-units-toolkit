#pragma once
#include <chrono>
#include <string>

namespace core {

// --- Unit conversion ---
double convert_temperature(double v, const std::string& from, const std::string& to);
double convert_length(double v, const std::string& from, const std::string& to);
double convert_weight(double v, const std::string& from, const std::string& to);
double convert_area (double v, const std::string& from, const std::string& to);
double convert_volume(double v, const std::string& from, const std::string& to);

std::string now_iso8601();

class Stopwatch {
public:
    Stopwatch();
    void start();
    void stop();
    void reset();
    double elapsed_seconds() const;
    bool running() const;
private:
    using clock = std::chrono::steady_clock;
    clock::time_point start_tp_;
    clock::duration   accumulated_{};
    bool running_ = false;
};

class CountdownTimer {
public:
    explicit CountdownTimer(double seconds);
    void start();
    void pause();
    void reset(double seconds);
    double remaining_seconds() const;
    bool expired() const;
    bool running() const;
private:
    using clock = std::chrono::steady_clock;
    double total_seconds_;
    clock::duration elapsed_before_start_{};
    clock::time_point start_tp_;
    bool running_ = false;
};

} // namespace core
