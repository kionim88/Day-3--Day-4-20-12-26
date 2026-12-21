#pragma once
#include "Result.hpp"
#include <string>

namespace nexus::core {

struct DeviceCommand {
    std::string deviceId;
    std::string commandName;
    std::string issuedBy;
};

class ICommandDispatcher {
public:
    virtual ~ICommandDispatcher() = default;
    virtual Result<void> dispatch(const DeviceCommand& command) = 0;
};

}