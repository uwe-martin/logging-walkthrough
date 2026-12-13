// =============================================================================
// Snippet 05: Runtime Initialization, RegistryAwareRecorderFactory & CompositeRecorder
// Sources (score_baselibs):
//   - score/mw/log/detail/registry_aware_recorder_factory.cpp (lines 135-180, 206-209)
//   - score/mw/log/detail/composite_recorder.cpp (lines 99-124)
// =============================================================================

// Link-time injected definition used by Runtime::Runtime()
std::unique_ptr<IRecorderFactory> CreateRecorderFactory() noexcept
{
    return std::make_unique<RegistryAwareRecorderFactory>();
}

// Runtime creation from logging.json (excerpt from CreateFromConfiguration)
std::vector<std::unique_ptr<Recorder>> recorders;
for (const auto& mode : result->GetLogMode())
{
    if (IsBackendAvailable(mode))
    {
        auto recorder = CreateRecorderForMode(mode, result.value(), memory_resource);
        if (recorder != nullptr)
        {
            recorders.emplace_back(std::move(recorder));
        }
    }
    else
    {
        // Requested LogMode not linked -> report error and fall back to console
        ReportInitializationError(Error::kRecorderFactoryUnsupportedLogMode, ...);
        ...
    }
}
if (recorders.size() == 1U) { return std::move(recorders[0]); }
return std::make_unique<CompositeRecorder>(std::move(recorders));

// CompositeRecorder packs one per-recorder SlotIndex into a single SlotHandle
score::cpp::optional<SlotHandle> CompositeRecorder::StartRecord(
    const std::string_view context_id, const LogLevel log_level) noexcept
{
    SlotHandle composite_slot{};
    ForEachRecorder(recorders_, [&](Recorder& recorder, SlotHandle::RecorderIdentifier id) {
        const auto result = recorder.StartRecord(context_id, log_level);
        if (result.has_value())
        {
            composite_slot.SetSlot(result->GetSlotOfSelectedRecorder(), id);
        }
    });
    return composite_slot;
}
