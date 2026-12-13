# Eclipse S-Core Logging — Feature Requirements (`feat_req__logging__*`)

Source: `score_logging` — [`score/mw/log/requirements/feature_requirements/feature_requirements.trlc`](../logging-fork/score/mw/log/requirements/feature_requirements/feature_requirements.trlc) (mirrored from `eclipse-score/score/docs/features/log_trace/logging/requirements/index.rst`).

Total: **42 logging feature requirements** (+ 1 cross-cutting `FEAT_ErrorHandling` ASIL-B requirement = **43 total**).

---

## 1. Timestamps, Severity & Entity Identification (7)

| ID | Safety | Requirement Summary |
|---|---|---|
| `feat_req__logging__timestamping_local` | QM | Support local timestamps for each log entry. |
| `feat_req__logging__timestamping_original` | QM | Support original timestamps for routed log entries. |
| `feat_req__logging__timestamping_sync` | QM | Support timestamp synchronization across different logging nodes. |
| `feat_req__logging__severity_levels` | QM | Support a log level for each log entry. |
| `feat_req__logging__prioritization` | QM | Prioritize logs on resource conflicts so critical logs are not lost. |
| `feat_req__logging__early_startup` | QM | Support logging of early startup events to capture critical initialization info. |
| `feat_req__logging__entity_identifier` | QM | Support logging entity identifiers (ECU / App / Context IDs) per log entry. |

## 2. Filtering, Runtime Control & Message Loss (6)

| ID | Safety | Requirement Summary |
|---|---|---|
| `feat_req__logging__filtering_log_levels` | QM | Support filtering by log levels. |
| `feat_req__logging__filtering_entity_id` | QM | Support filtering by logging entity identifiers. |
| `feat_req__logging__context_log_level` | QM | Allow context-specific log level activation at runtime. |
| `feat_req__logging__message_loss_detection` | QM | Detect and report any message loss. |
| `feat_req__logging__message_loss_handling` | QM | Handle message loss gracefully (e.g., buffering / prioritizing critical messages). |
| `feat_req__logging__qos_message_handling` | QM | Provide QoS for handling overflows or dropping log messages. |

## 3. Log Sources & Log Sinks (8)

| ID | Safety | Requirement Summary |
|---|---|---|
| `feat_req__logging__log_sources_user_app` | QM | Support user applications as log sources. |
| `feat_req__logging__log_sources` | QM | Support component features and platform as log sources. |
| `feat_req__logging__log_sinks_console` | QM | Support console as a log sink. |
| `feat_req__logging__log_sinks_local_fs` | QM | Support local file system as a log sink. |
| `feat_req__logging__log_sinks_cloud_drive` | QM | Support cloud-native drives via network as log sinks. |
| `feat_req__logging__log_sinks_network` | QM | Support network channels (incl. dedicated Ethernet channel) as log sinks. |
| `feat_req__logging__log_sinks_stdout` | QM | Ensure logs appear on `stdout` when running unit tests. |
| `feat_req__logging__boot_logging` | QM | Support logging data to memory surviving a reboot cycle. |

## 4. Configuration & Extensibility (12)

| ID | Safety | Requirement Summary |
|---|---|---|
| `feat_req__logging__config_log_level` | QM | Support configuration of log levels. |
| `feat_req__logging__sink_device` | QM | Support configuration of the log storage device / path. |
| `feat_req__logging__sink_multiple_device` | QM | Support multiple log storage devices. |
| `feat_req__logging__sink_strategy` | QM | Support configurable log storage strategy. |
| `feat_req__logging__config_buffer_size` | QM | Allow configuration of internal buffer sizes. |
| `feat_req__logging__config_storage_size` | QM | Allow configuration of storage size per log file. |
| `feat_req__logging__config_permissions` | QM | Allow configuration of permission settings for log access. |
| `feat_req__logging__config_log_filter` | QM | Allow configuration of log filters. |
| `feat_req__logging__config_entity_id` | QM | Allow configuration of logging entity IDs. |
| `feat_req__logging__config_on_demand` | QM | Support on-demand enabling/disabling of log storage/backends. |
| `feat_req__logging__config_fallback` | QM | Provide fallback configurations (app-wide / system-wide defaults). |
| `feat_req__logging__config_custom_types` | QM | Allow extensions for custom log types. |

## 5. Compatibility, Resources, Safety & Security (10)

| ID | Safety | Requirement Summary |
|---|---|---|
| `feat_req__logging__compat_os` | QM | Support QNX and Linux operating systems (encapsulated via OSAL). |
| `feat_req__logging__compat_languages` | QM | Support C++ and Rust programming languages. |
| `feat_req__logging__compat_dlt` | QM | Be DLT compatible (message format, send/receive, DLT tooling integration). |
| `feat_req__logging__resource_storage` | QM | Minimize storage resource consumption. |
| `feat_req__logging__resource_comm_channel` | QM | Minimize communication channel resource consumption. |
| `feat_req__logging__resource_runtime` | QM | Minimize runtime resource consumption. |
| `feat_req__logging__resource_performance` | QM | Maintain low impact on overall system performance. |
| `feat_req__logging__security_log_access` | QM | Ensure only authorized users can access log files. |
| `feat_req__logging__asil_support` | **ASIL B** | Support user function ASIL level with guaranteed Freedom from Interference (FFI). |
| `FEAT_ErrorHandling` *(cross-cutting)* | **ASIL B** | No C++ exceptions for error handling; resolve internally or return `score::Result`. |
