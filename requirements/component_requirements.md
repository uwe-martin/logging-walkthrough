# Eclipse S-Core Logging — Component Requirements (`comp_req__*`)

All component requirements across the three logging components in `score_baselibs` and `score_logging` (**45 total**).

---

## 1. Log Frontend (`comp__log` — `score_baselibs`) — 18 Requirements

Source: `score_baselibs` — `score/mw/log/docs/requirements/index.rst`.

| ID | Type | Safety | Requirement Summary |
|---|---|---|---|
| `comp_req__log__cfg_file` | Functional | QM | Load configurations from an application-specific configuration file. |
| `comp_req__log__cfg_file_loc` | Functional | QM | Discover app config in order: `MW_LOG_CONFIG_FILE` → `<cwd>/etc/logging.json` → `<cwd>/logging.json` → `<bin>/../etc/logging.json`. |
| `comp_req__log__global_config` | Functional | QM | Load global configuration from `/etc/ecu_logging_config.json`. |
| `comp_req__log__cfg_defaults` | Functional | QM | Fall back to hard-coded defaults for any missing configuration item. |
| `comp_req__log__cfg_precedence` | Functional | QM | Resolve each field with precedence: 1. App config → 2. Global config → 3. Defaults. |
| `comp_req__log__cfg_syntax_err` | Functional | QM | Discard config files with syntax errors and continue using other config sources. |
| `comp_req__log__cfg_invalid` | Functional | QM | Discard individual invalid configuration fields (out of range / bad format). |
| `comp_req__log__cfg_sink_device` | Functional | QM | Support configuring the file path where logs are written. |
| `comp_req__log__cfg_buffer_size` | Functional | QM | Support configuring the size of the internal buffer. |
| `comp_req__log__cfg_log_ecu_id` | Functional | QM | Support configuring a 4-char uppercase ASCII DLT ECU identifier. |
| `comp_req__log__cfg_log_app_id` | Functional | QM | Support configuring a 4-char uppercase ASCII DLT application identifier. |
| `comp_req__log__cfg_custom_types` | Functional | QM | Allow extensions for custom log types. |
| `comp_req__log__timestamp_local` | Functional | QM | Attach a local timestamp to each log entry. |
| `comp_req__log__system_logger` | Functional | QM | Support logging via `slog` backend for QNX deployments. |
| `comp_req__log__console_backend` | Functional | QM | Support outputting log messages to `stdout` when running unit tests. |
| `comp_req__log__local_allocation_strategy2` | Non-Func | **ASIL B** | Allocate heap memory only during initialization; satisfy runtime needs from pre-allocated bounded memory. |
| `comp_req__log__compat_os` | Interface | QM | Support QNX and Linux operating systems, encapsulated via OSAL. |
| `comp_req__log__compat_languages` | Interface | QM | Provide a logging API for C++ and Rust. |

---

## 2. `mw::log` Backend (`comp__mw_log_backend` — `score_logging`) — 18 Requirements

Source: `score_logging` — `docs/components/mw_log/requirements/requirements.rst`.

| ID | Category | Safety | Security | Requirement Summary |
|---|---|---|---|---|
| `comp_req__log__inactive_logstream` | Core | QM | NO | Perform no useful activity if `LogStream` log level is insufficient for context. |
| `comp_req__log__avoid_signal_processing` | Core | **ASIL B** | YES | Do not register any signal handler. |
| `comp_req__log__file_descriptor_flags` | Core | **ASIL B** | YES | Ensure owned file descriptors are not inherited by child processes (`FD_CLOEXEC` / `O_CLOEXEC`). |
| `comp_req__log__dlt_verbose_mode` | Core | QM | NO | Generate log messages in DLT verbose mode so Datarouter forwards without reprocessing. |
| `comp_req__log__autosar_log_trace_spec` | Core | QM | YES | Implement AUTOSAR Adaptive Platform "Specification of Log and Trace". |
| `comp_req__log__shm_file_permissions` | Core | **ASIL B** | YES | Create shared-memory files read-only for group and others (`0644`). |
| `comp_req__log__send_to_datarouter` | Remote | QM | NO | Hand over log messages to Datarouter when remote backend is used; never transmit to network directly. |
| `comp_req__log__remote_backend_activation` | Remote | QM | NO | Enable remote backend iff log mode contains `kRemote`. |
| `comp_req__log__forward_to_system_logger` | System | QM | NO | Forward logs to native system logger (`slogger2` on QNX, `syslog(3)` on Linux) when system backend is used. |
| `comp_req__log__system_backend_activation` | System | QM | NO | Enable system logger backend iff log mode contains `kSystem`. |
| `comp_req__log__log_loss_detect` | System/Core | QM | NO | Detect and report any message loss. |
| `comp_req__log__write_to_local_file` | File | QM | NO | Write logs to a file on the local file system when the file backend is used. |
| `comp_req__log__file_backend_activation` | File | QM | NO | Enable file backend iff log mode contains `kFile`. |
| `comp_req__log__local_allocation_strategy` | Non-Func | **ASIL B** | YES | Allocate heap memory only during initialization; use pre-allocated bounded memory at runtime. |
| `comp_req__log__avoid_locks` | Non-Func | **ASIL B** | YES | Free of time-unbound locks; limit wait time; mutual exclusion must include priority inversion protection. |
| `comp_req__log__cross_locking` | Non-Func | **ASIL B** | YES | Avoid cross-application and cross-thread dependencies; a logging loop shall not block other threads. |
| `comp_req__log__index_size_checking` | Non-Func | **ASIL B** | YES | Check indices and data sizes for plausibility; discard affected message on failure. |
| `comp_req__log__memory_bound_checking` | Non-Func | **ASIL B** | YES | Check memory boundaries before writing to shared memory; discard message on failure. |

*(Count check: 18 entries in `comp__mw_log_backend` — 13 functional + 5 non-functional. Total across all three components = **18 + 18 + 9 = 45** component requirements.)*

---

## 3. Datarouter (`comp__datarouter` — `score_logging`) — 9 Requirements

Source: `score_logging` — `docs/components/datarouter/requirements/requirements.rst`.

| ID | Category | Safety | Requirement Summary |
|---|---|---|---|
| `comp_req__data_router__dlt_server` | Service | QM | Implement a DLT server sending messages in DLT packet format. |
| `comp_req__data_router__dlt_udp_multicast` | Service | QM | Transmit DLT messages over UDP multicast. |
| `comp_req__data_router__dlt_multiple_channels` | Service | QM | Support multiple DLT log channels with independent destination and filter settings. |
| `comp_req__data_router__config_file` | Service | QM | Read deployment-specific config at `<datarouter_bin>/../etc/log-channels.json`. |
| `comp_req__data_router__dlt_channel_config` | Service | QM | Statically configure channel count/names, network output, log-level thresholds, and app/ctx assignments via `log-channels.json`. |
| `comp_req__data_router__dlt_message_filtering` | Service | QM | Filter DLT messages per channel by App ID, Context ID, and log-level threshold. |
| `comp_req__data_router__dlt_verbose_messages` | Service | QM | Support verbose DLT messages received from `mw::log` and forward them in verbose mode. |
| `comp_req__data_router__dlt_bw_quota_config` | Quotas | QM | Configure DLT bandwidth quotas in `log-channels.json`. |
| `comp_req__data_router__dlt_quota_bw_reduction` | Quotas | QM | Allow configuring drop behavior when a channel's bandwidth quota is exceeded. |
