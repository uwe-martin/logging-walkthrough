// =============================================================================
// Snippet 01: C++ Frontend — RAII LogStream Lifecycle
// Sources (score_baselibs):
//   - score/mw/log/logging.cpp (lines 35-38)
//   - score/mw/log/log_stream.cpp (lines 28-54, 85-92)
// =============================================================================

// 1. Application entry point (free function or Logger::LogInfo())
score::mw::log::LogStream score::mw::log::LogInfo() noexcept
{
    return score::mw::log::detail::LogStreamFactory::GetStream(LogLevel::kInfo);
}

// 2. LogStream constructor reserves a slot immediately via StartRecord()
LogStream::LogStream(Recorder& recorder,
                     Recorder& fallback_recorder,
                     const LogLevel log_level,
                     const std::string_view context_id) noexcept
    : recorder_{recorder},
      fallback_recorder_{fallback_recorder},
      context_id_(context_id.data() == nullptr ? kDefaultContextInStream : context_id),
      log_level_{log_level}
{
    // If log_level is disabled for context_id, slot_ stays empty (inactive stream fast-path).
    slot_ = recorder_.StartRecord(context_id_.GetStringView(), log_level_);
}

// 3. LogStream destructor flushes the slot automatically when the statement ends
LogStream::~LogStream() noexcept
{
    if (slot_.has_value())
    {
        CallOnRecorder(&Recorder::StopRecord, slot_.value());
    }
}

// 4. Explicit Flush() completes the current record and opens a fresh slot
void LogStream::Flush() noexcept
{
    if (slot_.has_value())
    {
        CallOnRecorder(&Recorder::StopRecord, slot_.value());
    }
    slot_ = CallOnRecorder(&Recorder::StartRecord, context_id_.GetStringView(), log_level_);
}
