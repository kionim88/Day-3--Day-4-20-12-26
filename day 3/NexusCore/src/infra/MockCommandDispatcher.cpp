#include "nexus/infra/MockCommandDispatcher.hpp"

namespace nexus::infra {

core::Result<void> MockCommandDispatcher::dispatch(const core::DeviceCommand&) {
    return core::Result<void>::Ok();
}

} 