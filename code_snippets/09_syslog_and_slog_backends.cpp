// =============================================================================
// Snippet 09: System Logger Backend (Linux SyslogBackend — Immediate Slot Release)
// Source (score_logging):
//   - score/mw/log/detail/syslog/syslog_recorder_factory.cpp (lines 25-34)
//   - score/mw/log/detail/syslog/syslog_backend.cpp (lines 136-180)
// =============================================================================

// SyslogRecorderFactory reuses baselibs' TextRecorder with SyslogBackend
std::unique_ptr<Recorder> SyslogRecorderFactory::CreateConcreteLogRecorder(
    const Configuration& config, score::cpp::pmr::memory_resource* memory_resource)
{
    auto backend = CreateSystemBackend(config, memory_resource);
    constexpr bool kCheckLogLevelForConsole = false;
    return std::make_unique<TextRecorder>(config, std::move(backend), kCheckLogLevelForConsole);
}

// SyslogBackend emits synchronously to syslog(3) and releases the slot immediately
void SyslogBackend::FlushSlot(const SlotHandle& slot) noexcept
{
    auto& log_entry =
        buffer_.GetUnderlyingBufferFor(slot.GetSlotOfSelectedRecorder()).GetLogEntry();

    const auto priority = ToSyslogPriority(log_entry.log_level);
    if (priority != SyslogPriority::kInvalid)
    {
        syslog_instance_->syslog(static_cast<std::int32_t>(priority),
                                 "%.*s,%.*s: %.*s",
                                 app_id_length, app_id_.c_str(),
                                 ctx_id_length, log_entry.ctx_id.GetStringView().data(),
                                 payload_length, log_entry.payload.data());
    }

    buffer_.ReleaseSlot(slot.GetSlotOfSelectedRecorder());
}
