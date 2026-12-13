#ifndef NANO_EDR_DEDUP_SINK_H
#define NANO_EDR_DEDUP_SINK_H

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>

#include "alert_sink.h"
#include "detection.h"

namespace nano_edr {

struct DedupKey {
    std::string rule{};
    std::string pid{};

    bool operator==(const DedupKey& other) const = default;
};

}  // namespace nano_edr

template <>
struct std::hash<nano_edr::DedupKey> {
    std::size_t operator()(const nano_edr::DedupKey& key) const noexcept {
        const std::size_t h1 = std::hash<std::string>{}(key.rule);
        const std::size_t h2 = std::hash<std::string>{}(key.pid);
        return h1 ^ (h2 << 1);
    }
};

namespace nano_edr {

class DedupSink {
 public:
    // inner — куда пропускать; period_ms — на сколько замолкать; suppressed —
    // куда считать подавленные, может быть nullptr.
    DedupSink(AlertSink inner, uint64_t period_ms, std::size_t* suppressed);

    void operator()(const Detection& detection);

 private:
    AlertSink inner_;
    uint64_t period_ms_ = 0;
    std::size_t* suppressed_ = nullptr;
    std::unordered_map<DedupKey, uint64_t> first_seen_{};
};

}  // namespace nano_edr

#endif  // NANO_EDR_DEDUP_SINK_H
