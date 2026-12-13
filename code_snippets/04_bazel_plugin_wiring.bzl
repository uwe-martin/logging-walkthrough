# =============================================================================
# Snippet 04: Bazel Plugin Targets (alwayslink = True + Build Flag Selection)
# Source (score_logging):
#   - score/mw/log/backend/BUILD (lines 29-112)
# =============================================================================

# Plugin: DLT File Logging — gated by config_KFile_Logging flag
cc_library(
    name = "file",
    srcs = select({
        "//score/mw/log/detail/flags:config_KFile_Logging": ["file_registrant.cpp"],
        "//conditions:default": [],
    }),
    deps = ["@score_baselibs//score/mw/log:minimal"] + select({
        "//score/mw/log/detail/flags:config_KFile_Logging": [
            "//score/mw/log/detail/file_recorder:file_recorder_factory",
        ],
        "//conditions:default": [],
    }),
    alwayslink = True,  # Forces linker to keep static BackendRegistrant TU
)

# Plugin: Remote DLT Logging — DLTv1 (DataRouter) or DLTv2 (GTL via shm_dma_enabled)
cc_library(
    name = "remote",
    srcs = select({
        "//score/mw/log/flags:Remote_Logging": ["remote_registrant.cpp"],
        "//score/mw/log/flags:config_use_shm_dma_enabled": [],
        "//conditions:default": [],
    }),
    deps = ["@score_baselibs//score/mw/log:minimal"] + select({
        "//score/mw/log/flags:Remote_Logging": [
            "//score/mw/log/detail/data_router:remote_dlt_recorder_factory",
        ],
        "//score/mw/log/flags:config_use_shm_dma_enabled": [
            "//score/mw/log/detail/dlt_trace:dlt_trace_registrant",
        ],
        "//conditions:default": [],
    }),
    alwayslink = True,
)

# OS-specific System Logger plugins (both register under LogMode::kSystem)
cc_library(
    name = "syslog",
    srcs = ["syslog_registrant.cpp"],
    target_compatible_with = ["@platforms//os:linux"],
    deps = ["//score/mw/log/detail/syslog:syslog_recorder_factory", "@score_baselibs//score/mw/log:minimal"],
    alwayslink = True,
)

cc_library(
    name = "slog",
    srcs = ["slog_registrant.cpp"],
    target_compatible_with = ["@platforms//os:qnx"],
    deps = ["//score/mw/log/detail/slog:slog_recorder_factory", "@score_baselibs//score/mw/log:minimal"],
    alwayslink = True,
)
