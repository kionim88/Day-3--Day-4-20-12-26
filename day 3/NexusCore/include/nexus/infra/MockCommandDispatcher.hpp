#pragma once
#include "nexus/core/DeviceCommand.hpp"

namespace nexus::infra {

class MockCommandDispatcher final : public core::ICommandDispatcher {
public:
    core::Result<void> dispatch(const core::DeviceCommand& command) override;
};

} 