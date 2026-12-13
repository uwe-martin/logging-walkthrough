// =============================================================================
// Snippet 10: Remote Backend (DataRouterBackend -> SharedMemoryWriter -> Datarouter)
// Sources (score_logging):
//   - score/mw/log/detail/data_router/data_router_backend.cpp (lines 50-70, 96-129)
//   - score/mw/log/detail/data_router/shared_memory/shared_memory_writer.cpp (lines 53-59)
// =============================================================================

// Startup: create SHM ring buffer + start background mw::com message client thread
DataRouterBackend::DataRouterBackend(const std::size_t number_of_slots,
                                     const LogRecord& initial_slot_value,
                                     DatarouterMessageClientFactory& message_client_factory,
                                     const Configuration& config,
                                     WriterFactory writer_factory)
    : Backend{}, buffer_{CheckForMaxCapacity(number_of_slots), initial_slot_value}
{
    auto writer = writer_factory.Create(
        config.GetRingBufferSize(), config.GetDynamicDatarouterIdentifiers(), config.GetAppId());
    if (writer.has_value())
    {
        std::ignore = ::score::platform::Logger::Instance(config, {}, std::move(writer.value()));
        message_client_ = message_client_factory.CreateOnce(
            writer_factory.GetIdentifier(), writer_factory.GetFileName());
        message_client_->Run();  // connects to datarouter & handles kAcquireRequest pulses
    }
}

// Hot path: serialize LogEntry into lock-free alternating SHM, then release slot
void DataRouterBackend::FlushSlot(const SlotHandle& slot) noexcept
{
    auto& log_entry =
        buffer_.GetUnderlyingBufferFor(slot.GetSlotOfSelectedRecorder()).GetLogEntry();
    switch (log_entry.log_level)
    {
        case LogLevel::kVerbose: TraceVerbose(log_entry); break;
        case LogLevel::kDebug:   TraceDebug(log_entry);   break;
        case LogLevel::kInfo:    TraceInfo(log_entry);    break;
        case LogLevel::kWarn:    TraceWarn(log_entry);    break;
        case LogLevel::kError:   TraceError(log_entry);   break;
        case LogLevel::kFatal:   TraceFatal(log_entry);   break;
        case LogLevel::kOff:
        default: break;
    }
    buffer_.ReleaseSlot(slot.GetSlotOfSelectedRecorder());
}

// Called by DataRouterMessageClientImpl on kAcquireRequest from datarouter:
// Atomically switches writers from odd <-> even SHM buffer and returns the old buffer ID.
ReadAcquireResult SharedMemoryWriter::ReadAcquire() noexcept
{
    const auto acquired = alternating_reader_.Switch();
    return ReadAcquireResult{acquired};
}
