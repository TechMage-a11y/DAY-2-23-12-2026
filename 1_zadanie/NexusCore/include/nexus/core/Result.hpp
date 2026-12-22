#pragma once
#include <string>
#include <optional>
#include <utility>

namespace nexus::core {

    template <typename T>
    class Result {
    public:
        static Result<T> Ok(T value) {
            return Result<T>(std::move(value), "");
        }

        static Result<T> Fail(std::string error) {
            return Result<T>(std::nullopt, std::move(error));
        }

        bool isOk() const noexcept { return value_.has_value(); }
        const T& value() const { return *value_; }
        const std::string& error() const noexcept { return error_; }

    private:
        Result(std::optional<T> val, std::string err)
            : value_(std::move(val)), error_(std::move(err)) {
        }

        std::optional<T> value_;
        std::string error_;
    };

    // Специализация для операций без возвращаемого значения
    template <>
    class Result<void> {
    public:
        static Result<void> Ok() { return Result<void>(true, ""); }
        static Result<void> Fail(std::string error) { return Result<void>(false, std::move(error)); }

        bool isOk() const noexcept { return ok_; }
        const std::string& error() const noexcept { return error_; }

    private:
        Result(bool ok, std::string err) : ok_(ok), error_(std::move(err)) {}

        bool ok_;
        std::string error_;
    };

} // namespace nexus::core