#include "os_source.h"

#include <print>
#include <stdexcept>
#include <string>
#include <utility>

#include "event.h"
#include "event_source.h"
#include "os_handle.h"

namespace nano_edr {

namespace {

Event MakeEventFromOs(const os_event* ev) {
    if (ev == nullptr) {
        throw std::invalid_argument("os_event is null");
    }
    EventParts parts;
    parts.ts = std::to_string(ev->ts);
    parts.type = ev->type ? ev->type : "";
    parts.pid = (ev->pid == 0) ? "" : std::to_string(ev->pid);
    for (size_t i = 0; i < ev->field_count; ++i) {
        parts.fields.push_back(Field{ev->fields[i].key, ev->fields[i].value});
    }
    return Event(std::move(parts));
}

}  // namespace

OsSource::OsSource(OsHandle handle) : handle_(std::move(handle)) {}

void OsSource::Trampoline(const os_event* ev, void* ctx) noexcept {
    if (ctx == nullptr) {
        return;
    }
    auto* handler = static_cast<IEventHandler*>(ctx);
    try {
        Event event = MakeEventFromOs(ev);
        handler->HandleEvent(event);
    } catch (const std::exception& e) {
        std::print(stderr, "ошибка обработки события: {}\n", e.what());
        handler->OnBroken();
    } catch (...) {
        std::print(stderr, "неизвестная ошибка\n");
        handler->OnBroken();
    }
}

void OsSource::Run(IEventHandler* handler) {
    if (const auto res = handle_.Subscribe(&OsSource::Trampoline, handler); !res) {
        throw std::runtime_error(res.error().Message());
    }
    if (const auto res = handle_.Start(); !res) {
        throw std::runtime_error(res.error().Message());
    }

    for (;;) {
        const auto outcome = handle_.Wait(1000);
        if (!outcome) {
            throw std::runtime_error(outcome.error().Message());
        }
        if (*outcome == WaitOutcome::kFinished) {
            break;
        }
        if (handler != nullptr) {
            handler->OnTick();
        }
    }
}

}  // namespace nano_edr
