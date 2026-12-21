#include "nexus/infra/CompositeLogger.hpp"

namespace nexus::infra {

void CompositeLogger::addLogger(core::ILogger& logger) {
    std::lock_guard<std::mutex> lock(mtx_);
    loggers_.push_back(&logger);
}

void CompositeLogger::log(core::LogLevel level, std::string_view module,
                          std::string_view message) {
    std::vector<core::ILogger*> copy;
    {
        std::lock_guard<std::mutex> lock(mtx_);
        copy = loggers_;
    }
    for (auto* l : copy) {
        l->log(level, module, message);
    }
}

} 