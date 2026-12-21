#pragma once
#include "nexus/core/IPlugin.hpp"
#include <mutex>
#include <string_view>

namespace nexus::plugins {

class MetricsCollectorPlugin final : public core::IPlugin {
public:
    std::string_view name() const noexcept override { return "MetricsCollectorPlugin"; }
    void initialize(core::IEventBus& bus, core::ILogger& logger) override;
    void shutdown() override;

private:
    void onDeviceRegistered(const core::DomainEvent& ev);
    void onTelemetryUpdated(const core::DomainEvent& ev);

    core::ILogger* logger_ = nullptr;
    std::mutex mtx_;
    int deviceCount_ = 0;
    int packetCount_ = 0;
    double minTemp_ = 0.0;
    double maxTemp_ = 0.0;
    bool hasTemp_ = false;
};

} 