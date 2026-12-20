#!/usr/bin/env bash
# *******************************************************************************
# Copyright (c) 2026 Contributors to the Eclipse Foundation
# SPDX-License-Identifier: Apache-2.0
# *******************************************************************************
# Renders all PlantUML (*.puml) and Graphviz (*.dot) diagrams in
# diagrams/source/ to PNG and SVG.
#
# Usage:
#   ./scripts/render_diagrams.sh
#   PLANTUML_BIN=/path/to/plantuml DOT_BIN=/path/to/dot ./scripts/render_diagrams.sh

set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SRC_DIR="${REPO_ROOT}/diagrams/source"
PNG_DIR="${REPO_ROOT}/diagrams/rendered/png"
SVG_DIR="${REPO_ROOT}/diagrams/rendered/svg"

find_plantuml() {
    if [[ -n "${PLANTUML_BIN:-}" && -x "${PLANTUML_BIN}" ]]; then
        echo "${PLANTUML_BIN}"
        return 0
    fi
    if command -v plantuml >/dev/null 2>&1; then
        command -v plantuml
        return 0
    fi
    # Fallback: native plantuml bundled in score_docs_as_code Bazel cache
    local cached
    cached="$(find "${HOME}/.cache/bazel" -maxdepth 6 -type f -name "plantuml" -executable 2>/dev/null | head -n 1 || true)"
    if [[ -n "${cached}" ]]; then
        echo "${cached}"
        return 0
    fi
    echo "ERROR: plantuml not found. Install plantuml or set PLANTUML_BIN." >&2
    return 1
}

find_dot() {
    if [[ -n "${DOT_BIN:-}" && -x "${DOT_BIN}" ]]; then
        echo "${DOT_BIN}"
        return 0
    fi
    if command -v dot >/dev/null 2>&1; then
        command -v dot
        return 0
    fi
    echo "ERROR: Graphviz 'dot' not found. Install graphviz or set DOT_BIN." >&2
    return 1
}

mkdir -p "${PNG_DIR}" "${SVG_DIR}"

shopt -s nullglob
PUML_FILES=("${SRC_DIR}"/*.puml)
DOT_FILES=("${SRC_DIR}"/*.dot)
if [[ ${#PUML_FILES[@]} -eq 0 && ${#DOT_FILES[@]} -eq 0 ]]; then
    echo "No .puml or .dot files found in ${SRC_DIR}" >&2
    exit 1
fi

if [[ ${#PUML_FILES[@]} -gt 0 ]]; then
    PLANTUML="$(find_plantuml)"
    echo "Using PlantUML: ${PLANTUML}"
    echo "Rendering ${#PUML_FILES[@]} PlantUML diagrams to PNG..."
    "${PLANTUML}" -tpng -o "${PNG_DIR}" "${PUML_FILES[@]}"

    echo "Rendering ${#PUML_FILES[@]} PlantUML diagrams to SVG..."
    "${PLANTUML}" -tsvg -o "${SVG_DIR}" "${PUML_FILES[@]}"
fi

# PlantUML names output files after the @startuml <name> when present.
# Normalize outputs so every <stem>.puml produces <stem>.png and <stem>.svg.
normalize_outputs() {
    local ext="$1"
    local out_dir="$2"
    for puml in "${PUML_FILES[@]}"; do
        local stem
        stem="$(basename "${puml}" .puml)"
        local target="${out_dir}/${stem}.${ext}"
        # Extract diagram name after @startuml (strip quotes and whitespace)
        local uml_name
        uml_name="$(grep -m1 '^@startuml' "${puml}" | sed -E 's/^@startuml[[:space:]]*//; s/^"//; s/"$//; s/[[:space:]]+$//' || true)"
        if [[ -n "${uml_name}" && "${uml_name}" != "${stem}" && -f "${out_dir}/${uml_name}.${ext}" ]]; then
            mv -f "${out_dir}/${uml_name}.${ext}" "${target}"
        fi
    done
}

if [[ ${#PUML_FILES[@]} -gt 0 ]]; then
    normalize_outputs png "${PNG_DIR}"
    normalize_outputs svg "${SVG_DIR}"
fi

if [[ ${#DOT_FILES[@]} -gt 0 ]]; then
    DOT="$(find_dot)"
    echo "Using Graphviz dot: ${DOT}"
    echo "Rendering ${#DOT_FILES[@]} Graphviz DOT diagrams to PNG & SVG..."
    for dotfile in "${DOT_FILES[@]}"; do
        stem="$(basename "${dotfile}" .dot)"
        "${DOT}" -Tpng -Gdpi=150 "${dotfile}" -o "${PNG_DIR}/${stem}.png"
        "${DOT}" -Tsvg "${dotfile}" -o "${SVG_DIR}/${stem}.svg"
    done
fi

echo "Done. Rendered files:"
ls -1 "${PNG_DIR}"/*.png
