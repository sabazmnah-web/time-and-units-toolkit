#include <pybind11/pybind11.h>
#include "core.hpp"
namespace py = pybind11;

PYBIND11_MODULE(_core, m) {
    m.def("convert_temperature", &core::convert_temperature);
    m.def("convert_length",      &core::convert_length);
    m.def("convert_weight",      &core::convert_weight);
    m.def("convert_area",        &core::convert_area);
    m.def("convert_volume",      &core::convert_volume);
    m.def("now_iso8601",         &core::now_iso8601);

    py::class_<core::Stopwatch>(m, "Stopwatch")
        .def(py::init<>())
        .def("start", &core::Stopwatch::start)
        .def("stop",  &core::Stopwatch::stop)
        .def("reset", &core::Stopwatch::reset)
        .def("elapsed_seconds", &core::Stopwatch::elapsed_seconds)
        .def("running",         &core::Stopwatch::running);

    py::class_<core::CountdownTimer>(m, "CountdownTimer")
        .def(py::init<double>())
        .def("start", &core::CountdownTimer::start)
        .def("pause", &core::CountdownTimer::pause)
        .def("reset", &core::CountdownTimer::reset)
        .def("remaining_seconds", &core::CountdownTimer::remaining_seconds)
        .def("expired", &core::CountdownTimer::expired)
        .def("running", &core::CountdownTimer::running);
}
