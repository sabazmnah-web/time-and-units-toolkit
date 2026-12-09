#include "core.hpp"
#include <chrono>
#include <ctime>
#include <stdexcept>
#include <unordered_map>

namespace core {
namespace {
using Table = std::unordered_map<std::string, double>;
double to_base(double v, const std::string& u, const Table& t) {
    auto it = t.find(u);
    if (it == t.end()) throw std::invalid_argument("unknown unit: " + u);
    return v * it->second;
}
double from_base(double v, const std::string& u, const Table& t) {
    auto it = t.find(u);
    if (it == t.end()) throw std::invalid_argument("unknown unit: " + u);
    return v / it->second;
}
const Table kLength = {{"m",1.0},{"km",1000.0},{"cm",0.01},{"mm",0.001},
                       {"in",0.0254},{"ft",0.3048},{"yd",0.9144},{"mi",1609.344}};
const Table kWeight = {{"g",1.0},{"kg",1000.0},{"mg",0.001},{"t",1e6},
                       {"oz",28.349523125},{"lb",453.59237}};
const Table kArea   = {{"m2",1.0},{"km2",1e6},{"cm2",1e-4},{"ha",1e4},
                       {"ft2",0.09290304},{"ac",4046.8564224}};
const Table kVolume = {{"l",1.0},{"ml",0.001},{"m3",1000.0},
                       {"gal",3.785411784},{"qt",0.946352946},{"cup",0.2365882365}};
}

double convert_temperature(double v, const std::string& f, const std::string& t) {
    double c;
    if      (f == "C") c = v;
    else if (f == "F") c = (v - 32.0) * 5.0 / 9.0;
    else if (f == "K") c = v - 273.15;
    else throw std::invalid_argument("temperature unit must be C/F/K");

    if      (t == "C") return c;
    else if (t == "F") return c * 9.0 / 5.0 + 32.0;
    else if (t == "K") return c + 273.15;
    throw std::invalid_argument("temperature unit must be C/F/K");
}
double convert_length(double v, const std::string& f, const std::string& t){ return from_base(to_base(v,f,kLength),t,kLength); }
double convert_weight(double v, const std::string& f, const std::string& t){ return from_base(to_base(v,f,kWeight),t,kWeight); }
double convert_area  (double v, const std::string& f, const std::string& t){ return from_base(to_base(v,f,kArea  ),t,kArea  ); }
double convert_volume(double v, const std::string& f, const std::string& t){ return from_base(to_base(v,f,kVolume),t,kVolume); }

std::string now_iso8601() {
    auto tp = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &tt);
#else
    localtime_r(&tt, &tm);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", &tm);
    return buf;
}

Stopwatch::Stopwatch() = default;

void Stopwatch::start() {
    if (running_) return;
    start_tp_ = clock::now();
    running_ = true;
}
void Stopwatch::stop() {
    if (!running_) return;
    accumulated_ += clock::now() - start_tp_;
    running_ = false;
}
void Stopwatch::reset() {
    accumulated_ = clock::duration::zero();
    running_ = false;
}
double Stopwatch::elapsed_seconds() const {
    auto d = accumulated_;
    if (running_) d += clock::now() - start_tp_;
    return std::chrono::duration<double>(d).count();
}
bool Stopwatch::running() const { return running_; }

CountdownTimer::CountdownTimer(double s) : total_seconds_(s) {}

void CountdownTimer::start() {
    if (running_ || expired()) return;
    start_tp_ = clock::now();
    running_ = true;
}
void CountdownTimer::pause() {
    if (!running_) return;
    elapsed_before_start_ += clock::now() - start_tp_;
    running_ = false;
}
void CountdownTimer::reset(double s) {
    total_seconds_ = s;
    elapsed_before_start_ = clock::duration::zero();
    running_ = false;
}
double CountdownTimer::remaining_seconds() const {
    auto d = elapsed_before_start_;
    if (running_) d += clock::now() - start_tp_;
    double rem = total_seconds_ - std::chrono::duration<double>(d).count();
    return rem < 0 ? 0 : rem;
}
bool CountdownTimer::expired() const { return remaining_seconds() <= 0.0; }
bool CountdownTimer::running() const { return running_; }

}
