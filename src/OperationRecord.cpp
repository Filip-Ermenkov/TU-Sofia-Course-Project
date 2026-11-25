#include "courier/OperationRecord.hpp"

#include <format>
#include <utility>

#include "Validation.hpp"
#include "courier/ValidationException.hpp"

namespace courier {

namespace {

// Only times that a calendar date can show: anything else comes from a damaged file and would
// overflow when it is turned into a date for display.
std::chrono::sys_seconds requireTime(std::chrono::sys_seconds time) {
    using namespace std::chrono;
    constexpr sys_seconds kFirst{sys_days{year{1970} / January / 1}};
    constexpr sys_seconds kLast{sys_days{year{10000} / January / 1} - seconds{1}};
    if (time < kFirst || time > kLast) {
        throw ValidationException(
            std::format("Invalid time: {} seconds", time.time_since_epoch().count()));
    }
    return time;
}

}  // namespace

OperationRecord::OperationRecord(OperationType type, TrackingId id, std::string details)
    : OperationRecord(type, id, std::move(details),
                      std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now())) {}

OperationRecord::OperationRecord(OperationType type, TrackingId id, std::string details,
                                 std::chrono::sys_seconds time)
    : type_(type),
      id_(id),
      details_(requireNotBlank("details", std::move(details))),
      time_(requireTime(time)) {}

OperationType OperationRecord::getType() const { return type_; }

const TrackingId& OperationRecord::getId() const { return id_; }

const std::string& OperationRecord::getDetails() const { return details_; }

std::chrono::sys_seconds OperationRecord::getTime() const { return time_; }

}  // namespace courier
