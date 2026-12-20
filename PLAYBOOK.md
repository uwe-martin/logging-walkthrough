# Presentation Playbook: Eclipse S-Core Logging Architecture Walkthrough

This playbook provides **complete, slide-by-slide instructions** for a generative AI (such as Microsoft Copilot for PowerPoint) to assemble a comprehensive technical presentation covering the Eclipse S-Core logging feature across both **`score_baselibs`** and **`score_logging`**.

---

## Global Instructions for the Presentation Generator (Copilot / AI)

- **Deck Format**: 16:9 widescreen, **25 slides**, technical architecture & implementation walkthrough.
- **Audience**: Eclipse S-Core platform developers, software architects, and functional safety / verification engineers.
- **Color Palette (consistent with all rendered diagrams)**:
  - Primary Accent (`score_baselibs`): Steel Blue `#3B7EA1` (light fill `#E8F4FA`)
  - Secondary Accent (`score_logging`): Warm Amber `#C87D28` (light fill `#FDEBD0`)
  - Sinks / Verified Accent: Green `#4CAF50` (light fill `#E8F5E9`)
  - Custom / Extension Accent: Purple `#8E24AA` (light fill `#F3E5F5`)
  - Safety Callout Badge (**ASIL B**): Crimson `#B85450` (light fill `#F8CECC`)
- **Typography & Code**:
  - Sans-serif body font (e.g., Segoe UI / Calibri / Inter), minimum 14 pt on content slides (10–11 pt allowed inside requirement summary tables).
  - Monospace font (Cascadia Code / Consolas) on dark slate (`#1E293B`) or light gray (`#F5F7FA`) card for all code snippets.
- **Using Assets in This Repository**:
  - Insert **PNGs** from `diagrams/rendered/png/` (or **SVGs** from `diagrams/rendered/svg/` where vector scaling is supported). Maintain aspect ratio; never stretch diagrams.
  - Pull exact code from `code_snippets/` and full requirement lists from `requirements/`.
  - Keep **On-Slide Content** scannable; move extended explanations into each slide's **Speaker Notes**.
  - **Preserve exact identifiers** (`feat_req__logging__*`, `comp_req__*`, class names, Bazel target names, file paths).

---

## Slide-by-Slide Blueprint

---

### Slide 1 — Title Slide
- **Layout**: Hero Title Slide with clean geometric accent bar (Steel Blue + Amber gradient).
- **Title**: Eclipse S-Core Logging Architecture Walkthrough
- **Subtitle**: Complete End-to-End Implementation Across `score_baselibs` and `score_logging`
- **Footer / Metadata**: Eclipse S-Core Project · C++ & Rust Logging Framework · ASIL B Frontend & Backend + QM Datarouter Daemon
- **Visual**: Optional subtle watermark or miniature inset of `diagrams/rendered/png/02_end_to_end_data_flows.png`.
- **Speaker Notes**:
  Welcome to the technical walkthrough of the Eclipse S-Core logging feature. This presentation traces logging from feature and component requirements all the way through C++ and Rust frontends, link-time plugin registration, pre-allocated slot buffers, every recorder and backend implementation, lock-free shared-memory IPC, and the `datarouter` DLT daemon.

---

### Slide 2 — Agenda & Architectural Pillars
- **Layout**: Two-Column (Left: 5-part Agenda; Right: 4 Architectural Pillar Cards).
- **Title**: Agenda & Key Architectural Principles
- **On-Slide Content**:
  - **Left Column — Walkthrough Agenda**:
    1. Feature & Component Requirements (ASIL B & QM)
    2. Repository Split & End-to-End Data Flows
    3. Frontend APIs (C++ & Rust) & Link-Time Plugin Wiring
    4. Slots, Zero-Copy Memory, & All Recorders / Backends
    5. Shared Memory IPC, Datarouter Daemon & Verification
    6. Docs-as-Code Traceability: Metamodel, Current State & Issue #309 Update
  - **Right Column — Core Design Pillars**:
    - **Zero Runtime Heap Allocation**: Pre-allocated fixed slot pools (`CircularAllocator`) + bounded `VerbosePayload`.
    - **Freedom from Interference (ASIL B)**: Lock-free/non-blocking hot path; QM `datarouter` reads client SHM read-only.
    - **Dependency Inversion via Link-Time Plugins**: `score_baselibs` never depends on `score_logging`.
    - **Separation of Format & Sink**: `Recorder` formats payloads; `Backend` owns slots and writes to sinks.
- **Speaker Notes**:
  Highlight the four design pillars upfront—every mechanism in the later slides (slots, `alwayslink`, alternating SHM buffers, watchdog notifications) exists directly to uphold these four pillars.

---

### Slide 3 — Feature Requirements (`feat_req__logging__*`)
- **Layout**: 2×3 Thematic Grid of Compact Requirement Cards (or Clean 2-Column Grouped Table).
- **Title**: Feature Requirements (`feat_req__logging__*`)
- **Subtitle**: 42 Logging Feature Requirements + Cross-Cutting `FEAT_ErrorHandling` (Source: `requirements/feature_requirements.md`)
- **Data Asset**: `requirements/feature_requirements.md`
- **On-Slide Content** *(render all requirement IDs grouped into 6 themed boxes)*:
  1. **Timestamps, Severity & Identity (7)**:
     - `timestamping_local`, `timestamping_original`, `timestamping_sync`
     - `severity_levels`, `prioritization`, `early_startup`, `entity_identifier`
  2. **Filtering & Loss Handling (6)**:
     - `filtering_log_levels`, `filtering_entity_id`, `context_log_level`
     - `message_loss_detection`, `message_loss_handling`, `qos_message_handling`
  3. **Sources & Sinks (8)**:
     - Sources: `log_sources_user_app`, `log_sources`
     - Sinks: `log_sinks_console`, `log_sinks_local_fs`, `log_sinks_cloud_drive`, `log_sinks_network`, `log_sinks_stdout`, `boot_logging`
  4. **Configuration & Extensibility (12)**:
     - `config_log_level`, `sink_device`, `sink_multiple_device`, `sink_strategy`, `config_buffer_size`, `config_storage_size`
     - `config_permissions`, `config_log_filter`, `config_entity_id`, `config_on_demand`, `config_fallback`, `config_custom_types`
  5. **Compatibility & Resources (7)**:
     - `compat_os` (QNX/Linux OSAL), `compat_languages` (C++/Rust), `compat_dlt`
     - `resource_storage`, `resource_comm_channel`, `resource_runtime`, `resource_performance`
  6. **Safety (ASIL B) & Security (3)** *(highlighted crimson border)*:
     - `asil_support` (**ASIL B**, FFI), `FEAT_ErrorHandling` (**ASIL B**, no exceptions, `score::Result`), `security_log_access` (QM)
- **Speaker Notes**:
  All IDs have prefix `feat_req__logging__` (except cross-cutting `FEAT_ErrorHandling`). Point out that `feat_req__logging__asil_support` and `FEAT_ErrorHandling` drive the ASIL-B constraints across both repos, while `compat_dlt`, `log_sinks_*`, and `config_*` drive the modular backend and Datarouter design.

---

### Slide 4 — Component Requirements: Log Frontend (`comp__log`)
- **Layout**: Structured 2-Column Table (18 requirements from `score_baselibs`).
- **Title**: Component Requirements — Log Frontend (`comp__log`, `score_baselibs`)
- **Subtitle**: 18 Requirements Covering Configuration, Types, Timestamps, Console/Slog, & ASIL-B Allocation
- **Data Asset**: `requirements/component_requirements.md` (Section 1)
- **On-Slide Content**:
  - **Configuration Discovery & Precedence (7 — QM)**:
    - `comp_req__log__cfg_file` — Load app-specific config file.
    - `comp_req__log__cfg_file_loc` — Order: `MW_LOG_CONFIG_FILE` → `<cwd>/etc/logging.json` → `<cwd>/logging.json` → `<bin>/../etc/logging.json`.
    - `comp_req__log__global_config` — Load `/etc/ecu_logging_config.json`.
    - `comp_req__log__cfg_defaults` — Hard-coded fallback defaults.
    - `comp_req__log__cfg_precedence` — Precedence: App → Global → Defaults.
    - `comp_req__log__cfg_syntax_err` — Discard syntax-invalid config files, keep other sources.
    - `comp_req__log__cfg_invalid` — Discard individual out-of-range/malformed fields.
  - **Config Fields, Format, Sinks & Compatibility (10 — QM)**:
    - Fields: `cfg_sink_device`, `cfg_buffer_size`, `cfg_log_ecu_id` (4-char ASCII), `cfg_log_app_id` (4-char ASCII).
    - Handling & Format: `cfg_custom_types`, `timestamp_local`.
    - Backends: `system_logger` (QNX slog), `console_backend` (`stdout` in unit tests).
    - Interfaces: `compat_os` (QNX/Linux via OSAL), `compat_languages` (C++ & Rust API).
  - **Safety-Critical Non-Functional (1 — ASIL B badge)**:
    - `comp_req__log__local_allocation_strategy2` — **ASIL B**: Heap allocation only during init; pre-allocated bounded memory at runtime.
- **Speaker Notes**:
  These 18 requirements are defined in `score_baselibs/score/mw/log/docs/requirements/index.rst` and satisfied by `comp__log`. Emphasize the robust configuration precedence and graceful error handling (discarding bad config files/fields without crashing).

---

### Slide 5 — Component Requirements: `mw::log` Backend (`comp__mw_log_backend`)
- **Layout**: Two-Column Structured Table (Left: Functional by Backend; Right: Core Safety/Security & ASIL-B Non-Functional).
- **Title**: Component Requirements — `mw::log` Backend (`comp__mw_log_backend`, `score_logging`)
- **Subtitle**: 18 Requirements (13 Functional + 5 ASIL-B Non-Functional)
- **Data Asset**: `requirements/component_requirements.md` (Section 2)
- **On-Slide Content**:
  - **Left Column — Functional (Core & Sinks)**:
    - **Core**: `inactive_logstream` (no work if level disabled), `dlt_verbose_mode`, `autosar_log_trace_spec`, `log_loss_detect`.
    - **Remote**: `send_to_datarouter` (no direct network send), `remote_backend_activation` (iff `kRemote`).
    - **System**: `forward_to_system_logger` (QNX `slogger2` / Linux `syslog(3)`), `system_backend_activation` (iff `kSystem`).
    - **File**: `write_to_local_file` (local FS file), `file_backend_activation` (iff `kFile`).
  - **Right Column — Safety & Security (All ASIL B + Security YES)**:
    - `avoid_signal_processing` — Never register signal handlers.
    - `file_descriptor_flags` — Set `FD_CLOEXEC`/`O_CLOEXEC` on all owned FDs.
    - `shm_file_permissions` — SHM files read-only for group/others (`0644`).
    - `local_allocation_strategy` — Heap allocation during init only.
    - `avoid_locks` — No time-unbound locks; priority-inversion protection.
    - `cross_locking` — No cross-thread/cross-app blocking.
    - `index_size_checking` — Plausibility checks on indices/sizes; discard on failure.
    - `memory_bound_checking` — Check bounds before SHM write; discard on failure.
- **Speaker Notes**:
  All 18 requirements live in `score_logging/docs/components/mw_log/requirements/requirements.rst`. Notice that 8 of the 18 requirements are **ASIL B + Security YES** — they directly shape `CircularAllocator`, `FileRecorderFactory` (`O_CLOEXEC`), `WriterFactory` (`0644`), and `WaitFreeAlternatingWriter`.

---

### Slide 6 — Component Requirements: Datarouter (`comp__datarouter`)
- **Layout**: Full-Width Table (9 requirements) + Bottom Safety-Boundary Callout Box.
- **Title**: Component Requirements — Datarouter Daemon (`comp__datarouter`, `score_logging`)
- **Subtitle**: 9 Functional Requirements (All QM — Isolated Daemon Process)
- **Data Asset**: `requirements/component_requirements.md` (Section 3)
- **On-Slide Content**:
  - **Datarouter Services (7 — QM)**:
    - `comp_req__data_router__dlt_server` — Implement a DLT server emitting DLT packet format.
    - `comp_req__data_router__dlt_udp_multicast` — Transmit DLT messages over UDP multicast.
    - `comp_req__data_router__dlt_multiple_channels` — Support multiple DLT channels (independent destinations & filters).
    - `comp_req__data_router__config_file` — Read `<datarouter_bin>/../etc/log-channels.json`.
    - `comp_req__data_router__dlt_channel_config` — Statically configure channel count/names, network, thresholds, app/ctx mappings.
    - `comp_req__data_router__dlt_message_filtering` — Per-channel filtering by App ID, Context ID, and log-level threshold.
    - `comp_req__data_router__dlt_verbose_messages` — Forward verbose DLT messages received from `mw::log`.
  - **DLT Bandwidth Quotas (2 — QM)**:
    - `comp_req__data_router__dlt_bw_quota_config` — Configure bandwidth quotas in `log-channels.json`.
    - `comp_req__data_router__dlt_quota_bw_reduction` — Configurable drop action when bandwidth quota is exceeded.
  - **Callout Strip**: **ASIL B ↔ QM Isolation**: Because `datarouter` runs in a separate QM process and only reads client SHM read-only, ASIL-B apps remain protected from daemon faults or network congestion.
- **Speaker Notes**:
  All 9 requirements are in `score_logging/docs/components/datarouter/requirements/requirements.rst`. Highlight how moving network I/O, JSON channel filtering, and quota management into a separate QM process keeps the ASIL-B client library small and deterministic.

---

### Slide 7 — Two-Repository Architecture & Boundary
- **Layout**: Left Diagram (65% width) + Right Key Takeaways (35% width).
- **Title**: Repository Boundary: `score_baselibs` vs. `score_logging`
- **Visual Asset**: `diagrams/rendered/png/01_mw_log_repository_boundary.png` *(reused from `logging-fork/docs/features/logging/architecture/_assets/mw_log_repository_boundary.puml`)*
- **On-Slide Content**:
  - **`score_baselibs` owns**:
    - C++ Frontend (`Logger`, `LogStream`, `Runtime`, `Configuration`, `CompositeRecorder`).
    - Shared primitives (`Recorder`, `Backend`, `CircularAllocator`, `LogRecord`, `TextRecorder`, `FileOutputBackend`).
    - Built-in `kConsole` fallback + Rust `score_log` facade & pure-Rust `stdout_logger`.
  - **`score_logging` owns**:
    - Production/optional backends (`kFile`, `kRemote`, `kSystem` Linux/QNX, `kCustom`).
    - Rust-to-C++ bridge (`score_log_bridge` + `adapter.cpp`).
    - Standalone `datarouter` DLT daemon.
  - **Single Cross-Repo Contract**: `mw::log::Recorder` interface + static `backend_table` registration (`dlopen` runtime loading is experimental only, not for production).
- **Speaker Notes**:
  Explain why `score_baselibs` has zero dependency on `score_logging`: any base library (like `mw::com` or `score::json`) can log using `score_baselibs` without pulling in `datarouter` or IPC dependencies. Concrete backends plug in strictly from `score_logging` at binary link time.

---

### Slide 8 — End-to-End Logging Data Flows (All Sinks)
- **Layout**: Full-Width Visual Diagram (78% height) + Compact Legend/Takeaway Strip at Bottom.
- **Title**: End-to-End Logging Data Flows: Frontends → Backends → Sinks
- **Visual Asset**: `diagrams/rendered/png/02_end_to_end_data_flows.png` *(custom overview diagram)*
- **On-Slide Content**:
  - **Diagram shows all 6 concrete flows**:
    1. C++ / Rust (`score_log_bridge`) → `kConsole` → `stdout`
    2. C++ / Rust → `kFile` → local `/tmp/<AppId>.dlt`
    3. C++ / Rust → `kRemote` → SHM + `mw::com` → `datarouter` → UDP multicast
    4. C++ / Rust → `kSystem` → Linux `syslog(3)` / QNX `slogger2`
    5. C++ / Rust → `kCustom` → user-defined sink
    6. Pure Rust (`score_log` → `stdout_logger`) → `stdout` (bypasses C++ `mw::log`)
  - **Bottom Strip**: Multiple `LogMode` flags (e.g., `kFile|kRemote`) fan out simultaneously via `CompositeRecorder`.
- **Speaker Notes**:
  Walk left-to-right / top-to-bottom across the diagram. Note that Rust applications can either join the exact same C++ `Runtime::GetRecorder()` pipeline via `score_log_bridge` or stay 100% pure Rust using `stdout_logger` (useful for lightweight binaries and unit tests).

---

### Slide 9 — Frontend APIs: C++ (`mw::log`) & Rust (`score_log`)
- **Layout**: Two-Column Code Comparison (Left: C++ RAII `LogStream`; Right: Rust `score_log_bridge` FFI).
- **Title**: Frontend Entry Points: C++ RAII `LogStream` & Rust FFI Bridge
- **Code Assets**:
  - `code_snippets/01_cpp_frontend_logstream.cpp`
  - `code_snippets/02_rust_bridge_ffi.cpp`
- **On-Slide Content**:
  - **Left — C++ `mw::log` (`baselibs`)**:
    - `mw::log::LogInfo()` / `Logger::LogError()` → `LogStreamFactory::GetStream()` → RAII `LogStream`.
    - **Ctor**: calls `Recorder::StartRecord(ctx, level)`. If level is disabled, `slot_` is empty → subsequent `<<` operators are no-ops (`comp_req__log__inactive_logstream`).
    - **`operator<<`**: dispatches typed `Recorder::Log(slot, val)` calls.
    - **Dtor / `Flush()`**: automatically calls `Recorder::StopRecord(slot)`.
  - **Right — Rust `score_log` + `score_log_bridge`**:
    - `score_log::info!()` invokes `ScoreLogBridge` (`Log` trait).
    - `adapter.cpp` exposes `extern "C"` wrappers (`recorder_get`, `recorder_start`, `log_*`, `recorder_stop`).
    - **Zero heap allocation across FFI**: Rust stack-allocates `SlotHandleStorage` matching `sizeof(SlotHandle) == 24`, `alignof == 8` (verified via `static_assert`), and C++ uses placement-`new`.
- **Speaker Notes**:
  Highlight the ABI `static_assert` in `adapter.cpp`—putting `SlotHandle` on the Rust stack avoids any heap allocation per log call across the C++/Rust boundary. Mention `stdout_logger` in `baselibs` as the pure-Rust alternative using `FixedBuf<N>`.

---

### Slide 10 — The Linking Process & Static Plugin Registration
- **Layout**: Left Component Diagram (55%) + Right Code & Bazel Snippets (45%).
- **Title**: Link-Time Wiring: `alwayslink = True` & Static Backend Registration
- **Visual Asset**: `diagrams/rendered/png/03_backend_registration_component.png` *(reused from `baselibs-fork/score/mw/log/docs/detailed_design/_assets/backend_registration_component_diagram.puml`)*
- **Code Assets**:
  - `code_snippets/03_link_time_registration.cpp`
  - `code_snippets/04_bazel_plugin_wiring.bzl`
- **On-Slide Content**:
  - **Key Distinction**: Link-time wiring connects **Frontend ↔ Available Plugin Factories**, *not* `Recorder ↔ Backend` (which each factory wires at runtime).
  - **Two Link-Time Mechanisms**:
    1. **Symbol Injection**: `:frontend` declares `CreateRecorderFactory()`; `:minimal` provides the single definition (`RegistryAwareRecorderFactory`) + constant-initialized `gBackendCreators[6]`.
    2. **Additive Plugins (`alwayslink = True`)**: Each target (`:file`, `:remote`, `:syslog`, `:slog`, `:custom`, `:backend_console`) forces its `*_registrant.cpp` into the binary.
  - **Static Init**: `const BackendRegistrant` runs before `main()`, writing its `Create*Recorder` pointer into `gBackendCreators[mode]`.
  - **Build-Time Gating**: Bazel `select()` flags (`config_KFile_Logging`, `Remote_Logging`, `shm_dma_enabled`, Linux vs. QNX `target_compatible_with`) omit unneeded backends from production binaries.
- **Speaker Notes**:
  Walk through why `alwayslink = True` is mandatory: no symbol in `*_registrant.cpp` is ever directly referenced by `main()` or `:frontend`, so without `alwayslink`, the linker would drop the archive member and the backend would silently never register. Note also that `gBackendCreators` is constant-initialized (zero-initialized at load time), avoiding the Static Initialization Order Fiasco.

---

### Slide 11 — Startup Sequence, Configuration & `CompositeRecorder`
- **Layout**: Left Sequence Diagram (60%) + Right Config/Code Callouts (40%).
- **Title**: 4-Phase Initialization, Config Precedence & `CompositeRecorder`
- **Visual Asset**: `diagrams/rendered/png/04_backend_registration_sequence.png` *(reused from `baselibs-fork/score/mw/log/docs/detailed_design/_assets/backend_registration_sequence_diagram.puml`)*
- **Code Assets**:
  - `code_snippets/05_runtime_and_factory.cpp`
  - `code_snippets/11_configuration_examples.json`
- **On-Slide Content**:
  - **4 Lifecycle Phases**:
    1. **Load time**: `gBackendCreators` zero-initialized.
    2. **Pre-`main()`**: Linked `BackendRegistrant` ctors populate slots `[0..4]`.
    3. **First log call**: Meyers' singleton `Runtime::Instance()` → `RegistryAwareRecorderFactory::CreateFromConfiguration()` → `TargetConfigReader` loads `logging.json` (App → Global → Defaults).
    4. **Shutdown**: `Runtime` destroys owned recorders; `gBackendCreators` is trivially destructible.
  - **Multiplexing & Fallback**:
    - 1 mode → returns that recorder directly.
    - >1 modes (e.g., `kFile|kRemote`) → wraps them in `CompositeRecorder`.
    - Unlinked mode or unreadable config → logs init error and falls back to `kConsole` (or `EmptyRecorder`).
- **Speaker Notes**:
  Point out `CompositeRecorder::StartRecord` in Snippet 05: it loops over up to 4 recorders and packs each active recorder's slot index into a single `SlotHandle`, allowing `LogStream` to broadcast to multiple sinks transparently without knowing `CompositeRecorder` exists.

---

### Slide 12 — Complete Recorder & Backend Architecture
- **Layout**: Top Class Diagram (60% height) + Bottom Summary Table (40% height).
- **Title**: All Recorders & Backends: Separation of Concerns
- **Visual Asset**: `diagrams/rendered/png/05_mw_log_recorders.png` *(reused from `logging-fork/score/mw/log/design/backend/mw_log_recorders.puml`)*
- **On-Slide Content**:
  - **Interfaces**: `mw::log::Recorder` (`StartRecord`, `Log`, `StopRecord`, `IsLogEnabled`) and `detail::Backend` (`ReserveSlot`, `GetLogRecord`, `FlushSlot`).
  - **Plugin Matrix (all 6 plugins)**:
    | Mode | Registrant / Factory | Recorder (Formatter) | Concrete Backend |
    |---|---|---|---|
    | `kConsole` | `ConsoleRecorderFactory` | `TextRecorder` (`TextFormat`) | `FileOutputBackend` (`TextMessageBuilder`, `stdout`) |
    | `kFile` | `FileRecorderFactory` | `FileRecorder` (`DLTFormat`) | `FileOutputBackend` (`DltMessageBuilder`, `.dlt` fd) |
    | `kRemote` | `RemoteDltRecorderFactory` | `DataRouterRecorder` (`DLTFormat`) | `DataRouterBackend` (SHM + `mw::com`) |
    | `kSystem` | `Syslog` / `SlogRecorderFactory` | `TextRecorder` (`TextFormat`) | `SyslogBackend` (Linux) / `SlogBackend` (QNX) |
    | `kCustom` | User `CustomRecorderFactory` | User `Recorder` | Optional (user-defined) |
  - **Special Recorders**: `CompositeRecorder` (multi-sink fan-out) & `EmptyRecorder` (no-op fallback).
- **Speaker Notes**:
  Emphasize how `TextRecorder` is reused across three plugins (`kConsole`, Linux `syslog`, QNX `slog`), and `FileOutputBackend` is reused across two (`kConsole` and `kFile`), because concrete factories inject the `Backend` into the `Recorder` constructor via dependency injection.

---

### Slide 13 — The Slot Concept & Zero-Copy `LogRecord` Memory Model
- **Layout**: Two-Column (Left: Code Snippets + Bullet Explanation; Right: Memory Model Diagram).
- **Title**: Pre-Allocated Slots & Zero-Copy `LogRecord` Design
- **Visual Asset**: `diagrams/rendered/png/06_slot_and_log_record_memory_model.png` *(custom diagram)*
- **Code Assets**:
  - `code_snippets/06_slot_and_circular_allocator.cpp`
  - `code_snippets/07_log_record_self_reference.cpp`
- **On-Slide Content**:
  - **Why Slots?**
    - **No runtime heap allocation**: Fixed pool allocated once at init (default: **8 slots × 2048 B**).
    - **Lock-free concurrency**: Each thread atomically claims its own `Slot<LogRecord>` (`TryUse()` CAS `false → true`).
    - **Bounded & non-blocking**: `CircularAllocator::AcquireSlotToWrite()` probes at most `buffer_.size()` slots; drops message if full.
  - **Opaque `SlotHandle` (24 B)**: Holds up to 4 `SlotIndex` (`uint16_t`) entries + `bitset<4>`; never exposes raw buffer pointers.
  - **Why `LogRecord` holds a self-reference**:
    - `LogEntry` stays a plain `SCORE_STRUCT_VISITABLE` struct (`ByteVector payload`) for SHM serialization.
    - `VerbosePayload` wraps `log_entry_.payload` via `std::reference_wrapper<ByteVector>` — **zero-copy** bounded writes (`reserve()` once, clamps overflow).
    - Custom **Rule of Five** (`SetupBuffer()`) rebinds `verbose_payload_` on copy/move so references never dangle.
- **Speaker Notes**:
  Explain the 3-phase slot transaction (`ReserveSlot` → `GetLogRecord` → `FlushSlot`) and preview the key difference in slot release timing: immediate release (`DataRouter`, `Syslog`, `Slog`) vs. deferred release (`FileOutputBackend`).

---

### Slide 14 — Console (`kConsole`) & Local File (`kFile`) Backends
- **Layout**: Left Architecture Diagram (55%) + Right Code & Notes (45%).
- **Title**: Console (`kConsole`) & Local File (`kFile`) — Shared `FileOutputBackend`
- **Visual Asset**: `diagrams/rendered/png/07_mw_log_file_backend.png` *(reused from `logging-fork/score/mw/log/design/backend/mw_log_file_backend.puml`)*
- **Code Asset**: `code_snippets/08_file_and_console_factories.cpp`
- **On-Slide Content**:
  - **Shared Format-Agnostic Backend**: `FileOutputBackend` (in `score_baselibs`, historically under `detail/text_recorder/` from a prior rename of `file_logging/`) uses `IMessageBuilder` to decouple output writing from message format:
    - **`ConsoleRecorderFactory`**: `TextRecorder` + `TextMessageBuilder` + `STDOUT_FILENO`.
    - **`FileRecorderFactory`**: `FileRecorder` + `DltMessageBuilder` (DLT Storage `"DLT\x01"` + Verbose headers) + `<log_file_path>/<app_id>.dlt`.
  - **Security & Flags**: `FileRecorderFactory` calls `fcntl_->open()` with `O_WRONLY | O_CREAT | O_CLOEXEC` (`0644`); `FileOutputBackend` sets `O_NONBLOCK | O_CLOEXEC` via `fcntl()`.
  - **Production Constraint**: `kFile` is **disabled in production** (`config_KFile_Logging` flag; `SlotDrainer` uses `std::mutex`).
- **Speaker Notes**:
  Call out the common misconception in tests/docs: the local `.dlt` file (`/tmp/<AppId>.dlt`) is written directly in-process by `FileRecorder` + `FileOutputBackend`, **not** by `datarouter`.

---

### Slide 15 — Non-Blocking File I/O & Deferred Slot Draining (`SlotDrainer`)
- **Layout**: Left Sequence Diagram (60%) + Right Key Mechanics (40%).
- **Title**: Deferred Slot Release: `SlotDrainer` & `NonBlockingWriter`
- **Visual Asset**: `diagrams/rendered/png/08_slot_drainer_sequence.png` *(reused from `baselibs-fork/score/mw/log/docs/detailed_design/_assets/slot_drainer_sequence_design.puml`)*
- **On-Slide Content**:
  - **The Challenge**: Because the FD (`stdout` or `.dlt`) is `O_NONBLOCK`, `write()` may perform a partial write or return `EAGAIN` / `EWOULDBLOCK`.
  - **How `FileOutputBackend` handles it**:
    - `FlushSlot(slot)` pushes `SlotHandle` onto `SlotDrainer`'s `circular_buffer_` and calls `Flush()`.
    - `SlotDrainer` pulls sequential spans from `IMessageBuilder::GetNextSpan()` (Header span → Payload span) and feeds `NonBlockingWriter::FlushIntoFile()`.
    - **Deferred Release**: The slot remains `in_use_ = true` until **every span** is written (`kDone`); only then does `SlotDrainer` call `allocator_->ReleaseSlot(slot)`.
    - On `kWouldBlock`, draining stops immediately; the next `ReserveSlot()` or `FlushSlot()` retries (bounded by `limit_slots_in_one_cycle_ = 32`).
- **Speaker Notes**:
  Contrast this with `SyslogBackend` and `DataRouterBackend`: here the `Slot<LogRecord>` acts as an asynchronous in-flight I/O buffer, so zero extra copies are needed even when the OS socket/pipe/file temporarily pushes back.

---

### Slide 16 — System Logger Backends (`kSystem`: Linux `syslog` & QNX `slogger2`)
- **Layout**: Left Sequence Diagram (58%) + Right Code & Comparison (42%).
- **Title**: System Logger Backends (`kSystem`): Linux `syslog` & QNX `slogger2`
- **Visual Asset**: `diagrams/rendered/png/09_syslog_backend_sequence.png` *(reused from `logging-fork/score/mw/log/design/backend/syslog_backend_sequence.puml`)*
- **Code Asset**: `code_snippets/09_syslog_and_slog_backends.cpp`
- **On-Slide Content**:
  - **Shared Recorder**: Both OS backends reuse `baselibs`'s `TextRecorder` (`check_log_level_for_console = false`).
  - **Linux (`SyslogBackend`)**:
    - Calls `openlog(app_id, LOG_PID | LOG_NDELAY, LOG_USER)` on init.
    - Maps `LogLevel` (`kFatal..kVerbose`) → `LOG_CRIT..LOG_DEBUG` (`kOff` skipped).
    - Emits `"%.*s,%.*s: %.*s"` (`app_id`, `ctx_id`, `payload`) via `score::os::Syslog` and immediately releases the slot.
  - **QNX (`SlogBackend`)**:
    - Registers a `slog2` buffer set (`SLOG2_DEBUG2`..`SLOG2_CRITICAL`), emits via `score::os::qnx::Slog2`, supports `LogSlog2Message` custom codes, and immediately releases the slot.
  - **OS Selection**: Mutually exclusive via Bazel `target_compatible_with` (`@platforms//os:linux` vs. `@platforms//os:qnx`).
- **Speaker Notes**:
  Note that `kSystem` is especially important for `feat_req__logging__early_startup` before `datarouter` or network interfaces are ready.

---

### Slide 17 — Remote DLT Path: High-Level & Client-Side Flow (`kRemote`)
- **Layout**: Two Stacked or Side-by-Side Diagrams (Left: Multi-App ECU Overview; Right: Verbose Sequence) + Compact Code Strip.
- **Title**: Remote DLT Path (`kRemote`): Overview & Client-Side Flow
- **Visual Assets**:
  - `diagrams/rendered/png/10_remote_logging_overview.png` *(reused from `logging-fork/docs/features/logging/architecture/_assets/remote_logging.puml`)*
  - `diagrams/rendered/png/11_verbose_logging_sequence.png` *(reused from `logging-fork/score/mw/log/design/backend/datarouter_backend/verbose_logging_sequence.puml`)*
- **Code Asset**: `code_snippets/10_datarouter_backend_and_shm.cpp`
- **On-Slide Content**:
  - **Per-App Client Flow (ASIL B)**:
    1. `DataRouterRecorder` checks log level, reserves a slot, formats verbose DLT arguments via `DLTFormat`, and tracks drops (`StatisticsReporter`, 5s interval).
    2. `DataRouterBackend::FlushSlot()` calls `Trace<Level>(log_entry)` (`score::platform::Logger`), serializing `LogEntry` into the app's shared-memory ring buffer (`SharedMemoryWriter::AllocAndWrite`), then **immediately releases the slot**.
  - **Multi-Application ECU Architecture**: C++ (`mw::log` + legacy `TRACE`) and Rust (`score_log_bridge`) apps each own a dedicated SHM file (`/tmp/logging.<appid>.<uid>.shmem` / `/dev/shmem/...`) read by one central QM `datarouter` daemon.
- **Speaker Notes**:
  Point out that `mw::log` never touches UDP sockets (`comp_req__log__send_to_datarouter`). Every app writes only to its own SHM segment, eliminating cross-application contention (`comp_req__log__cross_locking`).

---

### Slide 18 — Shared Memory Data Transfer & Control Channel IPC
- **Layout**: Top-Left IPC Overview (42%) + Right Alternating Buffer Protocol (58%).
- **Title**: Shared Memory Transfer: Double-Buffered Wait-Free Queue & IPC
- **Visual Assets**:
  - `diagrams/rendered/png/12_inter_process_communication.png` *(reused from `logging-fork/score/mw/log/design/backend/datarouter_backend/inter_process_communication.puml`)*
  - `diagrams/rendered/png/13_wait_free_alternating_buffers.png` *(reused from `logging-fork/score/mw/log/detail/wait_free_producer_queue/design/wait_free_alternating_buffers.puml`)*
- **On-Slide Content**:
  - **Two Separate Channels (`DataRouterBackend` ↔ `datarouter`)**:
    1. **Data Plane (Shared Memory)**: `WriterFactory` creates per-app SHM (`0644` permissions — client R/W, `datarouter` **read-only**; `O_CLOEXEC`). Default `ringBufferSize` = 2 MiB.
    2. **Control Plane (`mw::com` Message Passing)**: `DataRouterMessageClientImpl` runs a background thread connected to `/logging.datarouter_recv`. Max message 17 B, notification 1 B; untrusted inputs validated/ignored.
  - **Wait-Free Alternating Buffer (`WaitFreeAlternatingWriter`)**:
    - Two linear buffers: `control_block_odd` and `control_block_even`, selected by `switch_count`.
    - Producers atomically bump `number_of_writers` + `acquired_index`, copy length+payload, bump `written_index` (`Acquire` → `WriteData` → `Release`).
    - On `kAcquireRequest`, client calls `ReadAcquire()` → `Switch()` flips future writers to the other buffer.
    - Consumer waits until `number_of_writers == 0 && written_index == acquired_index`, then reads the frozen buffer **concurrently** while producers write to the other half!
- **Speaker Notes**:
  This double-buffering protocol is the heart of ASIL-B FFI: producers never block waiting for `datarouter` to finish reading, and `datarouter` never modifies producer memory (only `SharedMemoryWriter` in the client calls `Switch()`).

---

### Slide 19 — Client Session Lifecycle & Watchdog Fault Isolation
- **Layout**: Left Sequence Diagram (65%) + Right Resilience Highlights (35%).
- **Title**: Non-Blocking Session Handling & Watchdog Isolation
- **Visual Asset**: `diagrams/rendered/png/14_client_session_interaction_sequence.png` *(reused from `logging-fork/score/datarouter/doc/design/uml/client_session_interaction_sequence.puml`)*
- **On-Slide Content**:
  - **One Worker Thread, Many Clients**: `datarouter`'s `MpWorkerThread` serves all client sessions without blocking on any misbehaving client.
  - **Fire-and-Forget Acquire (`Notify`)**:
    - `connection.Notify(kAcquireRequest)` delivers an async pulse (`MsgDeliverEvent` on QNX) and returns immediately.
    - Healthy client swaps buffers (`ReadAcquire()`) and replies `kAcquireResponse`; `datarouter` reads SHM and resets that client's watchdog.
  - **Unhealthy / Stalled Client Isolation**:
    - If Client X crashes, starves, or stalls, `Notify()` still returns immediately — **Client A continues logging unaffected**.
    - After `max_allowed_misses` watchdog timeouts, `datarouter` tears down Client X's session and performs a **best-effort post-mortem read** of X's last mapped SHM buffer before cleanup.
- **Speaker Notes**:
  This directly verifies `comp_req__log__cross_locking` and FFI from the daemon side: a stalled application cannot starve other applications or hang `datarouter`, and crash logs sitting in SHM can still be recovered post-mortem.

---

### Slide 20 — Datarouter Daemon Internals: Parsing, Filtering, Quotas & UDP
- **Layout**: Two-Column Visuals (Left: Init & Message Processing Sequence; Right: Filtering Flow) + Bottom Output Summary.
- **Title**: Datarouter Daemon: Parsing, Multi-Channel Filtering, Quotas & UDP Multicast
- **Visual Assets**:
  - `diagrams/rendered/png/15_datarouter_init_and_processing.png` *(reused from `logging-fork/score/datarouter/doc/design/uml/datarouter_initialization_processing_sequence.puml`)*
  - `diagrams/rendered/png/16_dlt_message_filtering_backend.png` *(reused from `logging-fork/score/datarouter/doc/design/uml/dlt_message_filtering_backend.puml`)*
- **On-Slide Content**:
  - **Pipeline inside `datarouter`**:
    1. `SocketServer` / `DataRouter` creates a `SourceSession` + `LogParser` per client.
    2. `LogParser` dispatches each SHM record by type:
       - `LogEntry` → `DltVerboseHandler` → `DltLogServer::SendVerbose()`
       - Non-verbose trace → `DltNonverboseHandler` (metadata from `class-id.json`) → `SendNonVerbose()`
       - `FileTransferEntry` → `FileTransferStreamHandler` (reads local file, streams DLT file-transfer chunks on background thread)
    3. `DltLogServer` filters early per channel (`log-channels.json`: App ID / Ctx ID / threshold) and enforces **bandwidth quotas** (dropping excess traffic before socket copy).
    4. `DltLogChannel` packs DLT frames into UDP-sized buffers → `UdpStreamOutput` (`SOCK_DGRAM` / `IPPROTO_UDP`) → **UDP multicast**.
  - **Design Constraint**: `datarouter` outputs via **UDP multicast only** — it does **not** write log files to disk.
- **Speaker Notes**:
  Clarify that `src/persistency/` in `datarouter` (`IPersistentDictionary`) stores dynamic channel filter settings, not log files, and `FileTransferStreamHandler` reads existing files from disk to stream them out over UDP.

---

### Slide 21 — Extensibility, Testing & Verification Strategy
- **Layout**: Two-Column (Left: Custom Backends & Test Doubles; Right: Verification Pyramid & Traceability).
- **Title**: Extensibility, Verification & Requirements Traceability
- **On-Slide Content**:
  - **Left — Extensibility Hooks**:
    - **Build-time plugin (`LogMode::kCustom`)**: Link `//score/mw/log/backend:custom` with `--custom_recorder_impl=//your:target` (only needs `Recorder` + factory; `Backend` is optional).
    - **Runtime override**: `mw::log::SetLogRecorder(Recorder*)` swaps the active recorder (used with `FakeRecorder` in unit tests).
  - **Right — Two-Tier Verification (Eclipse S-Core Process)**:
    - **Unit Tests (`cc_test`, GTest + GMock)**:
      - Inject `BackendMock`, `FcntlMock`, `UnistdMock`, `MockSyslog` — zero real OS resources required.
      - Tagged `RecordProperty("PartiallyVerifies", "comp_req__...")`.
    - **Component Integration Tests (`score/test/component/`, pytest + ITF on Docker/QNX)**:
      - Run real apps (`logging_app`, `dlt_generator`, `filters_app`, `malloc_profiler`, `cross_locking_app`) + real `datarouter`.
      - Verify real `/tmp/*.dlt` files, UDP multicast capture (`python_dlt`), heap allocation, and cross-locking.
      - Tagged `fully_verifies=["comp_req__..."]` + architecture element links (`comp_arc_sta__*`, `comp_arc_dyn__*`).
- **Speaker Notes**:
  Mention how Sphinx-Needs (`score_docs_as_code`) aggregates GTest XML and pytest test properties into `docs/verification_report/stats.rst`, ensuring end-to-end traceability from `feat_req` → `comp_req` → architecture → passing test cases.

---

### Slide 22 — Docs-as-Code Traceability: Eclipse S-Core Sphinx-Needs Metamodel
- **Layout**: Full-Width Visual Diagram (72% height) + 3 Compact Bottom Legend/Rule Callouts.
- **Title**: Eclipse S-Core Traceability Metamodel (`metamodel.yaml`)
- **Subtitle**: How Sphinx-Needs Links Requirements, Architecture, Safety, Detailed Design & Verification (`score_docs_as_code` 9.2.0)
- **Visual Asset**: `diagrams/rendered/png/17_sphinx_needs_metamodel.png` *(custom Graphviz DOT diagram derived from `score_docs_as_code/metamodel.yaml`)*
- **On-Slide Content**:
  - **Requirements Cascade (Left)**: `stkh_req` ← `:derived_from:` `feat_req` ← `:derived_from:` `comp_req` (plus `aou_req` via `:covers:`), allocated to `feat` / `comp` via mandatory `:satisfied_by:`.
  - **Architecture & Safety Spine (Center / Right)**:
    - Feature & Component static/dynamic views (`feat_arc_sta/dyn`, `comp_arc_sta/dyn`) bind via `:belongs_to:` and satisfy requirements via `:fulfils:`.
    - Logical & realized interfaces (`logic_arc_int`, `real_arc_int`) connect components via `:implements:` / `:uses:`.
    - Safety analyses (`*_saf_fmea`, `*_saf_dfa`) point via `:violates:` to architecture elements and `:mitigated_by:` to requirements / `aou_req`.
  - **Verification & Design Boundary (Bottom)**:
    - Tests (`testcase`) link upward via `fully_verifies` / `partially_verifies` and roll into `mod_ver_report`.
    - Process documents (`document`) link via `:realizes:` to `workproduct`; **no formal metamodel link** exists yet from `comp_arc_*` down to markdown/unit detailed design (tracked in Issue #313).
- **Speaker Notes**:
  Explain that arrow direction in the diagram matches the actual Sphinx-Needs attribute owner (`declaring need -> referenced need`), while solid vs. dashed lines distinguish `mandatory_links` from `optional_links` in `metamodel.yaml`. Note that cross-repository links work via `[[needs.external_needs]]` in `ubproject.toml` importing `needs.json` from upstream Bazel dependencies (`score_platform`, `score_baselibs`).

---

### Slide 23 — Current Logging Traceability & Architecture (`main`, Pre-Issue #309)
- **Layout**: Top-Heavy Full-Width Architecture Map (70% height) + Compact Gap Summary Strip at Bottom.
- **Title**: Current Logging Traceability Across All 3 Repositories (`main`)
- **Subtitle**: Concrete Sphinx-Needs Links in `score_platform` (0.7.8), `score_logging` (`623a8884`), and `score_baselibs` (`2bc0dbaa`)
- **Visual Asset**: `diagrams/rendered/png/18_logging_traceability_current_main.png` *(custom Graphviz DOT diagram generated from `main`)*
- **On-Slide Content**:
  - **Three-Repo Concrete Ownership**:
    - `score_platform`: `feat__log_and_trace`, 46 logging `feat_req`s, public C++ & Rust `logic_arc_int`s.
    - `score_baselibs`: `comp__log` (18 `comp_req`s, 1 top-level `comp_arc_sta`, plus 6 `comp_arc_sta` & 9 `comp_arc_dyn` views inside `detailed_design/*.rst`, 5 unlinked `aou_req`s).
    - `score_logging`: `feat_arc_sta__logging__static_view`, `mod__logging` (grouping all 3 components across repos), `comp__mw_log_backend` (18 `comp_req`s + 2 internal `logic_arc_int`s), `comp__datarouter` (9 `comp_req`s), and cross-repo component tests.
  - **Key Gaps Identified on `main` (Red Dashed Boxes)**:
    1. **Feature Architecture Gap (Issue #309)**: `feat_arc_sta__logging__static_view` fulfils only **2/46** `feat_req`s (`asil_support`, `log_sources_user_app`), omits Rust/SHM/`msg_client` interfaces, lacks `:tags: logging`, and has **zero** `feat_arc_dyn__*` views.
    2. **Interface & Component Gaps**: No component declares `:implements:` on `logic_arc_int__log_rust__logging_rust`; `comp__log` has no `:implements:` link; 3 `comp_req`s lack `comp_arc_*` coverage (`remote_backend_activation`, `compat_os`, `timestamp_local`).
    3. **Safety & Detailed-Design Gaps**: `fmea.rst` / `dfa.rst` in both repos are still unfilled templates; `score_baselibs` has a tag mismatch (`+tags: logging` vs. `:tags: log`); `design/*.md` is unlinked (Issue #313).
- **Speaker Notes**:
  Point out the cross-repository verification links: pytest component tests in `score_logging/score/test/component/` reach across repo boundaries to verify `comp_arc_sta__log__static_view` and `comp_arc_*__log__cpp_*` in `score_baselibs`, plus a direct `fully_verifies` link on `feat_req__logging__log_sinks_console`. Use the red dashed boxes to motivate the Issue #309 fix on the next slide.

---

### Slide 24 — Proposed Feature Architecture Update (Issue #309)
- **Layout**: Top-Heavy Full-Width Architecture Map (68% height) + Structured Change Summary Strip (Before vs. After).
- **Title**: Proposed Feature Architecture Update — Closing Issue #309
- **Subtitle**: Updated Linkages on Branch `docs/feature-architecture-diagrams-309` (`8d80622f`) — Verified with `//:docs_check` & `//:docs`
- **Visual Asset**: `diagrams/rendered/png/19_logging_traceability_issue_309.png` *(custom Graphviz DOT diagram highlighting Issue #309 updates in bright teal/cyan)*
- **On-Slide Content**:
  - **Expanded Static View (`feat_arc_sta__logging__static_view` — ASIL B)**:
    - `:includes:` expanded from 1 → **all 4** logging interfaces (`log_cpp`, `log_rust`, `shared_memory`, `datarouter_msg_client`).
    - `:fulfils:` expanded from 2 → **5** `feat_req`s (`log_sources_user_app`, `asil_support`, `compat_dlt`, `resource_runtime`, `resource_performance`).
  - **3 New Dynamic Views (`feat_arc_dyn__*`, each with PlantUML sequence diagram)**:
    1. `feat_arc_dyn__logging__backend_activation` (`QM`) → `config_on_demand` (`feat_backend_activation_sequence.puml`).
    2. `feat_arc_dyn__logging__filtering_and_routing` (`QM`) → `severity_levels`, `filtering_log_levels`, `log_sinks_console`, `log_sinks_network`, `compat_dlt`, `resource_performance` (`feat_log_filtering_and_routing_sequence.puml`).
    3. `feat_arc_dyn__logging__error_isolation` (`ASIL_B`) → `error_handling_isolation`, `asil_support`, `resource_runtime` (`feat_error_isolation_sequence.puml`).
  - **Impact**: Feature-level coverage rises from **2 → 11** `feat_req`s (**all 10 Issue #309 requirements fulfilled**); `.. needextend::` adds `:+tags: logging` to both `feat_arc_sta` and `feat_arc_dyn` so inspection and safety-planning tables populate cleanly.
- **Speaker Notes**:
  Highlight why three focused `feat_arc_dyn` views were chosen over four: severity levels, two-tier filtering, console/network routing, DLT formatting, and performance share one cohesive runtime log-call flow, while backend activation (init-time) and error isolation (ASIL-B/QM fault containment) represent distinct operational flows. Note that remaining pre-existing gaps outside Issue #309's scope (e.g., Rust `:implements:`, FMEA/DFA templates, Issue #313) remain visibly tracked in red for follow-up issues.

---

### Slide 25 — Summary & Backend Comparison Matrix
- **Layout**: Full-Width Comparison Table + 3 Closing Takeaway Callouts.
- **Title**: Summary: Complete Logging Modes Comparison
- **On-Slide Content**:
  - **Comparison Matrix**:
    | Mode | Repo | Recorder | Output Format | Backend | Buffering / Release | Final Sink | Production? |
    |---|---|---|---|---|---|---|---|
    | `kConsole` | `baselibs` | `TextRecorder` | Plain text | `FileOutputBackend` | `SlotDrainer` (mutex, deferred) | `stdout` | Dev / Fallback |
    | `kFile` | `logging` + `baselibs` | `FileRecorder` | Binary DLT verbose | `FileOutputBackend` | `SlotDrainer` (mutex, deferred) | `/tmp/<AppId>.dlt` | Dev / Test only |
    | `kRemote` | `logging` | `DataRouterRecorder` | Binary DLT (+ NV) | `DataRouterBackend` → `datarouter` | Lock-free SHM (immediate) | UDP multicast | **Yes (ASIL B client)** |
    | `kSystem` | `logging` | `TextRecorder` | Plain text | `SyslogBackend` / `SlogBackend` | Direct emit (immediate) | `syslog(3)` / `slogger2` | **Yes (Early boot)** |
    | `kCustom` | `logging` + user | User `Recorder` | User-defined | Optional | User-defined | User-defined | Opt-in |
    | Rust `stdout` | `baselibs` | `score_log::Log` | Formatted text | `stdout_logger` | `FixedBuf<N>` | `stdout` | Dev / Unit tests |
  - **Key Takeaways**:
    1. **Clean Separation**: `score_baselibs` (frontend + shared primitives) stays independent of `score_logging` (backends + `datarouter`).
    2. **Safety by Design**: Pre-allocated slots, zero-copy `LogRecord`, wait-free alternating SHM, and watchdog-isolated QM `datarouter`.
    3. **Flexible Composition**: Choose available backends at **link time** (`alwayslink`), activate combinations at **runtime** (`logging.json` + `CompositeRecorder`).
- **Speaker Notes**:
  Close with Q&A and point reviewers to the source repositories (`eclipse-score/baselibs` and `eclipse-score/logging`) and the curated assets in `logging-walkthrough`.
