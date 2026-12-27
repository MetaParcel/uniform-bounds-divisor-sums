#!/bin/sh
set -eu
cd "$(dirname "$0")/../source"
export SOURCE_DATE_EPOCH=1798272000 FORCE_SOURCE_DATE=1 TZ=UTC
stem=P37_HEXAGON_MANUSCRIPT_V2
typeset_paper() {
    pdflatex -no-shell-escape -interaction=nonstopmode -halt-on-error -file-line-error -recorder "$stem.tex"
}
typeset_paper
bibtex "$stem"
typeset_paper
typeset_paper
if grep -Ei 'undefined|overfull|rerun to get|multiply defined|missing character|^!' "$stem.log" || grep -Ei 'warning--|error message' "$stem.blg"; then exit 1; fi
