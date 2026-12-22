#include "nexus/infra/InMemoryDeviceRepo.hpp"

namespace nexus::infra {

    core::Result<void> InMemoryDeviceRepo::save(const core::Device& device) {
        if (device.id.empty()) {
            return core::Result<void>::Fail("ID устройства не может быть пустым");
        }
        std::lock_guard<std::mutex> lock(mtx_);
        storage_[device.id] = device;
        return core::Result<void>::Ok();
    }

    core::Result<core::Device> InMemoryDeviceRepo::findById(std::string_view id) const {
        std::lock_guard<std::mutex> lock(mtx_);
        auto it = storage_.find(std::string(id));
        if (it == storage_.end()) {
            return core::Result<core::Device>::Fail("Устройство не найдено");
        }
        return core::Result<core::Device>::Ok(it->second);
    }

    std::vector<core::Device> InMemoryDeviceRepo::getAll() const {
        std::lock_guard<std::mutex> lock(mtx_);
        std::vector<core::Device> result;
        result.reserve(storage_.size());
        for (const auto& [key, dev] : storage_) {
            result.push_back(dev);
        }
        return result;
    }

} // namespace nexus::infra