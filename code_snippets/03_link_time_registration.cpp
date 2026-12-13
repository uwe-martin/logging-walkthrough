// =============================================================================
// Snippet 03: Link-Time Static Backend Plugin Registration
// Sources:
//   - score_baselibs: score/mw/log/backend_table.h (lines 35-116)
//   - score_baselibs: score/mw/log/backend_table.cpp (line 23)
//   - score_logging:  score/mw/log/backend/file_registrant.cpp (lines 27-55)
// =============================================================================

// --- In score_baselibs (backend_table.h / backend_table.cpp) ---
using RecorderCreatorFn = std::unique_ptr<Recorder> (*)(
    const detail::Configuration& config,
    score::cpp::pmr::memory_resource* memory_resource);

// Constant-initialized (zero-init at load time; safe before any dynamic constructors run).
std::array<RecorderCreatorFn, kMaxBackendSlots> gBackendCreators{};

struct BackendRegistrant final
{
    BackendRegistrant(const LogMode mode, RecorderCreatorFn creator) noexcept
    {
        RegisterBackend(mode, creator);  // writes gBackendCreators[ModeToSlotIndex(mode)]
    }
};

// --- In score_logging (file_registrant.cpp, linked via alwayslink = True) ---
namespace
{
std::unique_ptr<Recorder> CreateFileRecorder(const Configuration& config,
                                             score::cpp::pmr::memory_resource* memory_resource)
{
    FileRecorderFactory factory{score::os::Fcntl::Default(memory_resource)};
    return factory.CreateLogRecorder(config, memory_resource);
}

// Static constructor runs before main() and registers kFile in gBackendCreators[1].
const BackendRegistrant kFileRegistrant{LogMode::kFile, &CreateFileRecorder};
}  // namespace
