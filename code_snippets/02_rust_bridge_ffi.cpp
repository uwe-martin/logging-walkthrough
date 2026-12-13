// =============================================================================
// Snippet 02: Rust Frontend -> C++ Bridge (FFI Adapter)
// Source (score_logging):
//   - score/mw/log/rust/score_log_bridge/src/adapter.cpp (lines 26-88)
// =============================================================================

// Compile-time ABI verification: Rust stack-allocates SlotHandleStorage with matching layout.
static_assert(sizeof(SlotHandle) == 24);
static_assert(alignof(SlotHandle) == 8);

extern "C" {

// Fetch the active C++ Recorder (single recorder or CompositeRecorder) from Runtime.
Recorder* recorder_get() { return &Runtime::GetRecorder(); }

// Placement-new the returned SlotHandle into Rust's stack-allocated storage (zero heap alloc).
SlotHandle* recorder_start(Recorder* recorder, const char* context, size_t context_size,
                           LogLevel log_level, SlotHandle* slot) {
    auto start_result{recorder->StartRecord(std::string_view{context, context_size}, log_level)};
    if (start_result) {
        return new (slot) SlotHandle{*start_result};
    } else {
        return nullptr;
    }
}

void log_string(Recorder* recorder, SlotHandle* slot, const char* value, size_t size) {
    recorder->Log(*slot, std::string_view{value, size});
}

void recorder_stop(Recorder* recorder, SlotHandle* slot) {
    recorder->StopRecord(*slot);
}

}  // extern "C"
