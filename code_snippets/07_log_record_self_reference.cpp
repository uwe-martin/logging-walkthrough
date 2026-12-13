// =============================================================================
// Snippet 07: LogRecord Self-Referential Zero-Copy Design (Rule of Five)
// Sources (score_baselibs):
//   - score/mw/log/detail/log_record.h (lines 29-51)
//   - score/mw/log/detail/log_record.cpp (lines 28-36, 86-89)
//   - score/mw/log/detail/log_entry.h (lines 42-59, 93-101)
// =============================================================================

// LogEntry remains a plain SCORE_STRUCT_VISITABLE struct for SHM serialization
struct LogEntry
{
    LoggingIdentifier app_id{""};
    LoggingIdentifier ctx_id{""};
    ByteVector payload{};           // std::vector<char>, reserved once at startup
    std::uint8_t num_of_args{};
    LogLevel log_level{};
};
SCORE_STRUCT_VISITABLE(LogEntry, app_id, ctx_id, payload, num_of_args, log_level)

// LogRecord binds VerbosePayload (bounded non-owning writer) to log_entry_.payload
LogRecord::LogRecord(const std::size_t max_payload_size_bytes) noexcept
    : log_entry_{}, verbose_payload_(max_payload_size_bytes, log_entry_.payload)
{
}

// Copy/Move constructors & assignment must rebind the sibling reference via SetupBuffer()
void SetupBuffer(LogRecord& dst, const std::size_t capacity) noexcept
{
    // std::vector move assignment does not guarantee capacity preservation
    dst.GetLogEntry().payload.shrink_to_fit();
    dst.GetLogEntry().payload.reserve(capacity);

    // Rebind verbose_payload_ to dst's own log_entry_.payload (avoids dangling/aliasing)
    dst.GetVerbosePayload().SetBuffer(dst.GetLogEntry().payload);
}
