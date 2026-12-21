#include "nexus/plugins/MetricsCollectorPlugin.hpp"
#include <sstream>

namespace nexus::plugins {

void MetricsCollectorPlugin::initialize(core::IEventBus& bus, core::ILogger& logger) {
    logger_ = &logger;
    logger_->log(core::LogLevel::Info, name(), "Инициализация сборщика метрик");

    bus.subscribe("device.registered", [this](const core::DomainEvent& ev) {
        onDeviceRegistered(ev);
    });
    bus.subscribe("telemetry.updated", [this](const core::DomainEvent& ev) {
        onTelemetryUpdated(ev);
    });
}

void MetricsCollectorPlugin::onDeviceRegistered(const core::DomainEvent&) {
    std::lock_guard<std::mutex> lock(mtx_);
    ++deviceCount_;
}

void MetricsCollectorPlugin::onTelemetryUpdated(const core::DomainEvent& ev) {
    auto sep = ev.payload.find(':');
    if (sep == std::string::npos) return;
    try {
        double temp = std::stod(ev.payload.substr(sep + 1));
        std::lock_guard<std::mutex> lock(mtx_);
        ++packetCount_;
        if (!hasTemp_) {
            minTemp_ = maxTemp_ = temp;
            hasTemp_ = true;
        } else {
            if (temp < minTemp_) minTemp_ = temp;
            if (temp > maxTemp_) maxTemp_ = temp;
        }
    } catch (...) {
        
    }
}

void MetricsCollectorPlugin::shutdown() {
    std::lock_guard<std::mutex> lock(mtx_);
    if (!logger_) return;
    std::ostringstream oss;
    oss << "Итоги: устройств=" << deviceCount_
        << ", пакетов=" << packetCount_
        << ", t_min=" << minTemp_
        << ", t_max=" << maxTemp_;
    logger_->log(core::LogLevel::Info, name(), oss.str());
}

} 