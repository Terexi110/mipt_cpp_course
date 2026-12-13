#include "os_handle.h"

#include <cstdint>
#include <expected>
#include <string>
#include <utility>

#include "os.h"
#include "os_error.h"

namespace nano_edr {

std::expected<OsHandle, OsError> OsHandle::Open(
    const std::string& config_path) {
    os_handle* raw = nullptr;
    const os_status status = os_init(config_path.c_str(), &raw);
    if (status != OS_OK) {
        return std::unexpected(
            MakeOsError(status, "os_init(" + config_path + ")"));
    }
    return OsHandle(raw);
}

OsHandle::~OsHandle() {
    if (handle_ != nullptr) {
        os_free(handle_);
        handle_ = nullptr;
    }
}

OsHandle::OsHandle(OsHandle&& other) noexcept
    : handle_(std::exchange(other.handle_, nullptr)) {}

OsHandle& OsHandle::operator=(OsHandle&& other) noexcept {
    if (this != &other) {
        if (handle_ != nullptr) {
            os_free(handle_);
        }
        handle_ = std::exchange(other.handle_, nullptr);
    }
    return *this;
}

std::expected<void, OsError> OsHandle::Subscribe(os_event_cb callback,
                                                 void* context) {
    const os_status status = os_event_subscribe(handle_, callback, context);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, "os_event_subscribe"));
    }
    return {};
}

std::expected<void, OsError> OsHandle::Start() {
    const os_status status = os_start(handle_);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, "os_start"));
    }
    return {};
}

std::expected<WaitOutcome, OsError> OsHandle::Wait(uint32_t timeout_ms) {
    const os_status status = os_wait(handle_, timeout_ms);
    if (status == OS_TIMEOUT) {
        return WaitOutcome::kTimeout;
    }
    if (status == OS_OK || status == OS_STOPPED) {
        return WaitOutcome::kFinished;
    }
    return std::unexpected(MakeOsError(status, "os_wait"));
}

void OsHandle::Stop() {
    if (handle_ != nullptr) {
        os_stop(handle_);
    }
}

std::expected<void, OsError> OsHandle::Kill(uint32_t pid,
                                            uint64_t expected_start_time) {
    const os_status status =
        os_process_kill(handle_, pid, expected_start_time);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(
            status, "os_process_kill(" + std::to_string(pid) + ")"));
    }
    return {};
}

std::expected<void, OsError> OsHandle::MoveFile(const std::string& from,
                                                const std::string& to) {
    const os_status status = os_file_move(handle_, from.c_str(), to.c_str());
    if (status != OS_OK) {
        return std::unexpected(
            MakeOsError(status, "os_file_move(" + from + ")"));
    }
    return {};
}

std::expected<void, OsError> OsHandle::DeleteFile(const std::string& path) {
    const os_status status = os_file_delete(handle_, path.c_str());
    if (status != OS_OK) {
        return std::unexpected(
            MakeOsError(status, "os_file_delete(" + path + ")"));
    }
    return {};
}

std::expected<ProcessInfo, OsError> OsHandle::QueryProcess(uint32_t pid) {
    os_process_info raw{};
    const os_status status = os_process_get_info(handle_, pid, &raw);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(
            status, "os_process_get_info(" + std::to_string(pid) + ")"));
    }
    return ProcessInfo{
        .pid = raw.pid,
        .ppid = raw.ppid,
        .image = raw.image,
        .cmdline = raw.cmdline,
        .user = raw.user,
        .start_time = raw.start_time,
    };
}

}  // namespace nano_edr
