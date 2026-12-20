# Eclipse S-Core Logging — Presentation Walkthrough Playbook & Assets

This repository collects the **slide-by-slide presentation playbook** and **supporting assets** (PlantUML and Graphviz DOT sources, pre-rendered PNG/SVG graphics, curated code snippets, and authoritative requirement tables) describing the complete Eclipse S-Core logging feature across **`score_platform`**, **`score_baselibs`**, and **`score_logging`**.

It is designed to be fed directly into a generative AI (such as **Microsoft Copilot for PowerPoint**) to generate a complete 25-slide technical walkthrough presentation.

---

## Repository Layout

```text
logging-walkthrough/
├── README.md                  # You are here — overview & Copilot usage guide
├── PLAYBOOK.md                # 25-slide presentation blueprint (layout, bullets, visuals, code, speaker notes)
├── METHODOLOGY.md             # How the playbook & assets were created + update checklist for future iterations
├── scripts/
│   └── render_diagrams.sh     # Re-renders all diagrams/source/*.{puml,dot} -> PNG & SVG
├── diagrams/
│   ├── source/                # 19 diagram sources (14 reused .puml + 2 custom .puml + 3 custom Graphviz .dot)
│   └── rendered/
│       ├── png/               # Pre-rendered PNGs (ready for PowerPoint / Copilot insertion)
│       └── svg/               # Pre-rendered SVGs (vector versions)
├── code_snippets/             # 11 curated C++ / Bazel / JSON excerpts with source provenance
└── requirements/
    ├── feature_requirements.md    # All 43 feature requirements (feat_req__logging__* + FEAT_ErrorHandling)
    └── component_requirements.md  # All 45 component requirements (comp__log, comp__mw_log_backend, comp__datarouter)
```

---

## Using This Repository with Copilot / Generative AI

1. Provide `PLAYBOOK.md`, `requirements/`, `code_snippets/`, and `diagrams/rendered/png/` to Copilot (or attach/upload the repository folder to your presentation workflow).
2. Use a prompt such as:

   > Create a 16:9 PowerPoint presentation following `PLAYBOOK.md` slide by slide (Slides 1–25). Follow the Global Instructions for color palette, typography, and layout. Insert the exact PNG diagrams referenced on each slide from `diagrams/rendered/png/`, include the referenced excerpts from `code_snippets/` in monospace code boxes, preserve all exact requirement IDs from `requirements/`, and place the Speaker Notes section of each slide into PowerPoint's speaker notes pane.

3. Review the generated slides, verify diagram aspect ratios (avoid stretching wide sequence diagrams), and adjust table font sizes on Slides 3–6 if needed.

---

## Re-Rendering Diagrams

If you edit or sync any `.puml` or `.dot` file in `diagrams/source/`:

```bash
./scripts/render_diagrams.sh
```

The script uses `plantuml` from `$PATH` / `$PLANTUML_BIN` (or automatically discovers the native PlantUML binary from a local Bazel `@score_docs_as_code` cache) and Graphviz `dot` from `$PATH` / `$DOT_BIN`.

---

## Updating for Future Iterations

See [`METHODOLOGY.md`](METHODOLOGY.md) for the exact baseline commits (`score_logging` and `score_baselibs`), upstream `.puml` provenance table, and step-by-step update checklist.
