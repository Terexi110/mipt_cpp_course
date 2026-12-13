#ifndef NANO_EDR_OSSOURCE_H
#define NANO_EDR_OSSOURCE_H

#include "event_source.h"
#include "os_handle.h"

namespace nano_edr {

class OsSource : public IEventSource {
 public:
    explicit OsSource(OsHandle handle);

    void Run(IEventHandler* agent) override;

    OsHandle* os() override { return &handle_; }

    static void Trampoline(const os_event* ev, void* ctx) noexcept;

 private:
    OsHandle handle_;
};

}  // namespace nano_edr

#endif  // NANO_EDR_OSSOURCE_H
