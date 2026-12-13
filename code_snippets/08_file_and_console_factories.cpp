// =============================================================================
// Snippet 08: Shared FileOutputBackend Used by Both Console and File Factories
// Sources:
//   - score_baselibs: score/mw/log/detail/text_recorder/console_recorder_factory.cpp (lines 25-47)
//   - score_logging:  score/mw/log/detail/file_recorder/file_recorder_factory.cpp (lines 37-78)
// =============================================================================

// --- ConsoleRecorderFactory (score_baselibs): plain text to STDOUT_FILENO ---
std::unique_ptr<Backend> ConsoleRecorderFactory::CreateConsoleLoggingBackend(
    const Configuration& config, score::cpp::pmr::memory_resource* memory_resource) noexcept
{
    auto message_builder = std::make_unique<TextMessageBuilder>(config.GetEcuId());
    auto allocator = std::make_unique<CircularAllocator<LogRecord>>(
        config.GetNumberOfSlots(), LogRecord{config.GetSlotSizeInBytes()});

    return std::make_unique<FileOutputBackend>(
        std::move(message_builder), STDOUT_FILENO, std::move(allocator),
        score::os::FcntlImpl::Default(memory_resource),
        score::os::Unistd::Default(memory_resource));
}

// --- FileRecorderFactory (score_logging): binary DLT to <log_file_path>/<app_id>.dlt ---
std::unique_ptr<Backend> FileRecorderFactory::CreateFileLoggingBackend(
    const Configuration& config, score::cpp::pmr::memory_resource* memory_resource) noexcept
{
    const std::string file_name{
        std::string(config.GetLogFilePath()) + "/" + std::string(config.GetAppId()) + ".dlt"};

    // O_CLOEXEC satisfies comp_req__log__file_descriptor_flags
    const auto descriptor_result = fcntl_->open(
        file_name.data(),
        score::os::Fcntl::Open::kWriteOnly | score::os::Fcntl::Open::kCreate |
            score::os::Fcntl::Open::kCloseOnExec,
        score::os::Stat::Mode::kReadUser | score::os::Stat::Mode::kWriteUser |
            score::os::Stat::Mode::kReadGroup | score::os::Stat::Mode::kReadOthers);
    if (!descriptor_result.has_value()) { return nullptr; }

    auto message_builder = std::make_unique<DltMessageBuilder>(config.GetEcuId());
    auto allocator = std::make_unique<CircularAllocator<LogRecord>>(
        config.GetNumberOfSlots(), LogRecord{config.GetSlotSizeInBytes()});

    return std::make_unique<FileOutputBackend>(
        std::move(message_builder), descriptor_result.value(), std::move(allocator),
        score::os::Fcntl::Default(memory_resource),
        score::os::Unistd::Default(memory_resource));
}
