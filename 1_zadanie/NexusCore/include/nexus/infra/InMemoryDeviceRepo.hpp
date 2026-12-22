#pragma once
#include "nexus/core/IRepository.hpp"
#include <unordered_map>
#include <mutex>

namespace nexus::infra {

    class InMemoryDeviceRepo final : public core::IDeviceRepository {
    public:
        core::Result<void> save(const core::Device& device) override;
        core::Result<core::Device> findById(std::string_view id) const override;
        std::vector<core::Device> getAll() const override;
    private:
        mutable std::mutex mtx_;
        std::unordered_map<std::string, core::Device> storage_;
    };

} // namespace nexus::infra