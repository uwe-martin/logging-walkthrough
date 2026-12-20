# Methodology: How This Presentation Playbook & Assets Were Created

This document explains the end-to-end process used to build `PLAYBOOK.md` and its supporting assets so future iterations can keep the presentation synchronized with upstream changes in **`eclipse-score/baselibs`** and **`eclipse-score/logging`**.

---

## 1. Baseline Source Repositories Inspected

All architecture facts, requirement tables, diagrams, and code excerpts were verified directly against local clones of both repositories (no assumptions or synthetic APIs):

| Repository | Local Path Used | Branch / Version | Baseline Commit | Scope Covered |
|---|---|---|---|---|
| `eclipse-score/logging` | `../logging-fork` | `main` (`623a8884`) & `docs/feature-architecture-diagrams-309` (`8d80622f`) | `623a8884` / `8d80622f` | Concrete backends (`file`, `remote`, `syslog`, `slog`, `custom`), `score_log_bridge`, `datarouter` daemon, requirements, component tests, current (`main`) & proposed (#309) feature architecture linkages |
| `eclipse-score/baselibs` | `../baselibs-fork` | `main` | `2bc0dbaa` | C++ frontend (`mw::log`), `Runtime`, `backend_table`, `RegistryAwareRecorderFactory`, `CompositeRecorder`, `Slot`/`CircularAllocator`/`LogRecord`, `TextRecorder`, `FileOutputBackend`/`SlotDrainer`, Rust `score_log` + `stdout_logger`, frontend requirements & architecture docs |
| `eclipse-score/score` (`score_platform`) | Bazel external cache (`score_platform+/needs.json`) | `0.7.8` | — | `feat__log_and_trace`, 46 logging `feat_req`s, public C++/Rust `logic_arc_int`s, stakeholder requirement links |
| `eclipse-score/docs-as-code` (`score_docs_as_code`) | Bazel external cache (`metamodel.yaml`) | `9.2.0` | — | Authoritative Sphinx-Needs metamodel (`mandatory_links`, `optional_links`, work products, inspection & verification rules) |

---

## 2. Step-by-Step Creation Process

### Step 1 — Codebase & Data-Flow Audit
We traced every logging path directly in C++, Rust, and Bazel `BUILD` files across both repos:
1. **Frontend & Dispatch (`score_baselibs`)**: `logging.cpp`, `logger.cpp`, `log_stream.cpp`, `runtime.cpp`, `backend_table.{h,cpp}`, `registry_aware_recorder_factory.cpp`, `composite_recorder.cpp`, `log_mode.h`, `score/log_rust/{score_log,stdout_logger}/lib.rs`.
2. **Link-Time Plugin Wiring**: `score/mw/log/BUILD` (`:frontend`, `:minimal`, `:console`, `:backend_table`) in `baselibs`, and `score/mw/log/backend/BUILD` + `*_registrant.cpp` (`alwayslink = True` + `select()` flags) in `logging`.
3. **Slot & Memory Model (`score_baselibs`)**: `slot.h`, `circular_allocator.h`, `slot_handle.h`, `log_record.{h,cpp}`, `log_entry.h`, `verbose_payload.{h,cpp}`, `configuration.h`.
4. **Concrete Recorders & Backends**:
   - Console (`baselibs`): `console_recorder_factory.cpp`, `text_recorder.cpp`, `file_output_backend.cpp`, `slot_drainer.cpp`.
   - File (`logging`): `file_recorder_factory.cpp`, `file_recorder.cpp`, `dlt_message_builder.cpp`.
   - System (`logging`): `syslog_recorder_factory.cpp`, `syslog_backend.cpp`, `slog_recorder_factory.cpp`, `slog_backend.cpp`.
   - Remote (`logging`): `remote_dlt_recorder_factory.cpp`, `data_router_recorder.cpp`, `data_router_backend.cpp`, `shared_memory_writer.cpp`, `legacy_non_verbose_api/tracing.cpp`.
   - Custom (`logging`): `custom_registrant.cpp`, `custom_recorder_example/*`.
   - Rust Bridge (`logging`): `score/mw/log/rust/score_log_bridge/src/{score_log_bridge.rs,adapter.cpp}`.
5. **Datarouter Daemon (`logging`)**: `dlt_log_server.cpp`, `dlt_log_channel.cpp`, `udp_stream_output.cpp`, `socketserver.cpp`, `filetransfer_stream.cpp`, `persistentlogging_config.cpp`, plus `docs/components/datarouter/architecture/component_architecture.rst`.

### Step 2 — Requirements Extraction (100% Authoritative)
Instead of summarizing requirements from memory, we extracted every requirement ID, safety level, and description directly from the normative specification files:
- **Feature requirements (42 + 1 cross-cutting = 43)** → [`requirements/feature_requirements.md`](requirements/feature_requirements.md)
  - Source: `logging-fork/score/mw/log/requirements/feature_requirements/feature_requirements.trlc`
- **Log Frontend component requirements (18)** → [`requirements/component_requirements.md`](requirements/component_requirements.md) §1
  - Source: `baselibs-fork/score/mw/log/docs/requirements/index.rst`
- **`mw::log` Backend component requirements (18)** → [`requirements/component_requirements.md`](requirements/component_requirements.md) §2
  - Source: `logging-fork/docs/components/mw_log/requirements/requirements.rst`
- **Datarouter component requirements (9)** → [`requirements/component_requirements.md`](requirements/component_requirements.md) §3
  - Source: `logging-fork/docs/components/datarouter/requirements/requirements.rst`

### Step 3 — Diagram Selection, Authoring & Rendering
1. **Audit of existing `.puml` assets**: Both repos contain ~80 PlantUML files. We inspected candidate diagrams to filter out outdated/redundant/overly granular ones and selected **14 high-value diagrams** that match the current implementation cleanly.
2. **Custom gap-filling & traceability diagrams (5)**: Where no single existing `.puml` covered a cross-cutting concept or Sphinx-Needs traceability view cleanly for a slide, we authored two PlantUML diagrams and three Graphviz DOT diagrams:
   - `diagrams/source/02_end_to_end_data_flows.puml` — unifies C++/Rust frontends, `CompositeRecorder`, all 5 `LogMode`s, pure-Rust `stdout_logger`, `datarouter`, and all output sinks.
   - `diagrams/source/06_slot_and_log_record_memory_model.puml` — visualizes `SlotHandle` → `CircularAllocator<LogRecord>` → `Slot<LogRecord>` → `LogRecord` (`verbose_payload_` referencing `log_entry_.payload`).
   - `diagrams/source/17_sphinx_needs_metamodel.dot` — generic Eclipse S-Core Sphinx-Needs linkage metamodel derived from `score_docs_as_code` `9.2.0` `metamodel.yaml`.
   - `diagrams/source/18_logging_traceability_current_main.dot` — concrete cross-repo Sphinx-Needs dependency graph for logging on `main` (`623a8884`, pre-Issue #309), highlighting existing traceability gaps.
   - `diagrams/source/19_logging_traceability_issue_309.dot` — updated cross-repo Sphinx-Needs dependency graph incorporating the Issue #309 feature architecture changes (`docs/feature-architecture-diagrams-309` @ `8d80622f`).
3. **Exact mapping of reused and custom diagrams to upstream sources**:

| Local File (`diagrams/source/`) | Upstream Source Path |
|---|---|
| `01_mw_log_repository_boundary.puml` | `logging-fork/docs/features/logging/architecture/_assets/mw_log_repository_boundary.puml` |
| `02_end_to_end_data_flows.puml` | *Custom (authored in this repo)* |
| `03_backend_registration_component.puml` | `baselibs-fork/score/mw/log/docs/detailed_design/_assets/backend_registration_component_diagram.puml` |
| `04_backend_registration_sequence.puml` | `baselibs-fork/score/mw/log/docs/detailed_design/_assets/backend_registration_sequence_diagram.puml` |
| `05_mw_log_recorders.puml` | `logging-fork/score/mw/log/design/backend/mw_log_recorders.puml` |
| `06_slot_and_log_record_memory_model.puml` | *Custom (authored in this repo)* |
| `07_mw_log_file_backend.puml` | `logging-fork/score/mw/log/design/backend/mw_log_file_backend.puml` |
| `08_slot_drainer_sequence.puml` | `baselibs-fork/score/mw/log/docs/detailed_design/_assets/slot_drainer_sequence_design.puml` |
| `09_syslog_backend_sequence.puml` | `logging-fork/score/mw/log/design/backend/syslog_backend_sequence.puml` |
| `10_remote_logging_overview.puml` | `logging-fork/docs/features/logging/architecture/_assets/remote_logging.puml` |
| `11_verbose_logging_sequence.puml` | `logging-fork/score/mw/log/design/backend/datarouter_backend/verbose_logging_sequence.puml` |
| `12_inter_process_communication.puml` | `logging-fork/score/mw/log/design/backend/datarouter_backend/inter_process_communication.puml` |
| `13_wait_free_alternating_buffers.puml` | `logging-fork/score/mw/log/detail/wait_free_producer_queue/design/wait_free_alternating_buffers.puml` |
| `14_client_session_interaction_sequence.puml` | `logging-fork/score/datarouter/doc/design/uml/client_session_interaction_sequence.puml` |
| `15_datarouter_init_and_processing.puml` | `logging-fork/score/datarouter/doc/design/uml/datarouter_initialization_processing_sequence.puml` |
| `16_dlt_message_filtering_backend.puml` | `logging-fork/score/datarouter/doc/design/uml/dlt_message_filtering_backend.puml` |
| `17_sphinx_needs_metamodel.dot` | *Custom Graphviz DOT (derived from `score_docs_as_code` 9.2.0 `metamodel.yaml`)* |
| `18_logging_traceability_current_main.dot` | *Custom Graphviz DOT (extracted from `score_platform` 0.7.8, `logging-fork` `main` @ `623a8884`, `baselibs-fork` `main` @ `2bc0dbaa`)* |
| `19_logging_traceability_issue_309.dot` | *Custom Graphviz DOT (extracted from `score_platform` 0.7.8, `logging-fork` `docs/feature-architecture-diagrams-309` @ `8d80622f`, `baselibs-fork` `main` @ `2bc0dbaa`)* |

4. **Rendering & Visual QA**:
   - Rendered all 19 diagrams (16 PlantUML + 3 Graphviz DOT) to both **PNG** (for direct PowerPoint/Copilot embedding) and **SVG** (for lossless scaling) using [`scripts/render_diagrams.sh`](scripts/render_diagrams.sh), which automatically finds `plantuml` (or falls back to the native PlantUML binary cached by `@score_docs_as_code` in `~/.cache/bazel`) and Graphviz `dot`.
   - Normalized PlantUML filenames so every `NN_name.puml` maps 1:1 to `NN_name.png` and `NN_name.svg` (overriding PlantUML's default of naming outputs after `@startuml <id>`).
   - Visually inspected all custom PNGs (including the three Graphviz traceability graphs) to confirm readability, zero Graphviz warnings, no overlapping labels, and clean slide proportions.

### Step 4 — Curating Code Snippets
We extracted 11 focused, slide-sized snippets into `code_snippets/`, stripping boilerplate license headers and Coverity comments while preserving exact symbol names, types, and source file + line-number provenance headers at the top of each snippet.

### Step 5 — Designing the Playbook for Generative AI (Copilot)
`PLAYBOOK.md` was structured specifically for downstream AI slide generation:
- Explicit **global style rules** (palette matched to the diagram colors, font minimums, layout guidance).
- **25 focused slides** so dense topics (like 45 component requirements, the shared-memory + watchdog protocol, and Sphinx-Needs traceability across metamodel / `main` / Issue #309) are split cleanly instead of crammed onto unreadable slides.
- Explicit separation of **On-Slide Content** (short, scannable) vs. **Speaker Notes** (deep technical context).
- Exact relative paths to every diagram (`diagrams/rendered/png/*.png`), code snippet (`code_snippets/*`), and requirements sheet (`requirements/*.md`).

---

## 3. How to Update & Iterate on This Playbook

When `eclipse-score/baselibs` or `eclipse-score/logging` evolves, follow this checklist to refresh the presentation cleanly:

1. **Check for upstream drift** since the baseline commits (`623a8884` / `8d80622f` in `logging`, `2bc0dbaa` in `baselibs`):
   ```bash
   git -C ../logging-fork log --oneline 623a8884..HEAD -- docs/ score/mw/log/ score/datarouter/
   git -C ../baselibs-fork log --oneline 2bc0dbaa..HEAD -- score/mw/log/ score/log_rust/
   ```
2. **Refresh requirements** if any `.rst` or `.trlc` files changed:
   - Re-check `requirements/feature_requirements.md` and `requirements/component_requirements.md` and update slide counts in Slides 3–6 of `PLAYBOOK.md`.
3. **Sync reused `.puml` diagrams**:
   - Copy updated upstream `.puml` files using the provenance table in Section 2 above.
   - Update `02_end_to_end_data_flows.puml` or `06_slot_and_log_record_memory_model.puml` if new backends (e.g., DLTv2/GTL or dynamic `dlopen` plugins) become default/production.
   - Re-render all PNGs & SVGs:
     ```bash
     ./scripts/render_diagrams.sh
     ```
4. **Refresh code snippets**:
   - Check each file listed in the header comment of `code_snippets/01..11` for API or line-number changes.
5. **Update `PLAYBOOK.md` & baseline commit SHAs**:
   - Adjust affected slides in `PLAYBOOK.md` and update the baseline commit table at the top of this `METHODOLOGY.md`.
6. **Re-run AI slide generation** using the prompt template in [`README.md`](README.md).
