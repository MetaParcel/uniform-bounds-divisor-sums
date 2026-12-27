# Uniform Bounds for Divisor Sums of Differences of Powers and Fixed-Support Integers

**Edgar Espinoza** · [ORCID](https://<scrubbed-url-domain>/0009-0003-9145-9019)  
**Published preprint:** [Hexagon, version 1 (December 27, 2026)](https://<scrubbed-url-domain>/2612.09382v1)  
**Hexagon identifier:** [`hexagon:2612.09382v1`](https://<scrubbed-url-domain>/2612.09382v1)  
**Zenodo DOI:** [10.5281/zenodo.25690523](https://<scrubbed-url-domain>/10.5281/zenodo.25690523)  
**Repository release:** [v1.0.0](https://<scrubbed-url-domain>/MetaParcel/uniform-bounds-divisor-sums/releases/tag/v1.0.0)

[Read the paper (PDF)](source/P37_HEXAGON_MANUSCRIPT_V2.pdf) · [LaTeX source](source/P37_HEXAGON_MANUSCRIPT_V2.tex) · [Bibliography](source/P37_PUBLICATION_REFERENCES_V2.bib) · [Citation metadata](CITATION.cff)

## Abstract

For distinct coprime positive integers supported on a fixed finite nonempty set of primes, the gcd of the absolute prime valuations of $A/B$ controls the reciprocal divisor sums of both $|A-B|$ and $A+B$. If the gcd is $m$, the common bound has order at most $m/\varphi(m)$, uniformly in the heights. For $2^n-3$ the gcd is always one. The paper also treats fixed shifts, optimal joint growth of the two signs and the distribution on moving progressions.

The fixed-support argument uses [Cureton–Thorner, v2](https://<scrubbed-url-domain>/2610.00200v2) and [Frei–Sofos–Widmer, v2](https://<scrubbed-url-domain>/abs/2610.18491v2). Section 4 identifies the external inputs and the weaker prime-level premise sufficient for the main bound. The paper does not use the separate external critical-line claim.

## Verification and scope

This is predominantly AI-generated mathematical work under human research direction. It underwent AI-led research, theorem extraction, adversarial review and adjudication. It has received no independent human mathematical verification. No proof-assistant certification of this paper or claim of worldwide priority is made. See [mathematical provenance](docs/Provenance.md).

Proposition 7 proves a strict lower bound of 1.620468979990899425 on an odd progression. The [numerical supplement](docs/Numerical-supplement.md) separates computations repeated in this edition from later reported values. Exact suprema remain open.

## Reproducibility

Use a clean copy. The reference build used pdfTeX 1.40.26 and BibTeX 0.99d from TeX Live 2025/dev with Latin Modern. Standard LaTeX packages are listed in the source. The build runs locally without shell escape or a network connection. Different TeX installations, fonts or package revisions may change the PDF digest.

```sh
sha256sum -c SHA256SUMS
sh scripts/build.sh
sha256sum -c SHA256SUMS
sh scripts/replay.sh quick
OMP_NUM_THREADS=6 sh scripts/replay.sh full
```

The quick replay uses Python 3.10 or later with the standard library. It verifies all 126,612 prime powers, evaluates the stored totals with exact arithmetic and runs small checks. The full replay adds the four prime enumerations in the paper and the five short supplementary windows. It needs GNU C++17 with 128-bit integer arithmetic and OpenMP. The comparison fails on the first differing result. With optional SymPy installed, run `python3 scripts/sample.py` as a second check on the five short windows.

The stand-alone [Hexagon source archive](release/HEXAGON_SOURCE.zip) contains the TeX and BibTeX files. Compile using pdfLaTeX, BibTeX and two further pdfLaTeX runs. For the complete computational certificate, retain the repository directory structure.

## Supporting files

- [Progression residues](data/crt.tsv) and [target powers](data/powers.tsv) provide headerless input tables.
- [Base check](results/base.json), [first range](results/extension.tsv), [second range](results/upper.tsv), [restricted ranges](results/pairs.tsv), and [exact arithmetic](results/check.json) support Proposition 7.
- [Additional sample calculations](results/later-sample.tsv) are illustrative, not part of the proved bounds.
- [Citation metadata](CITATION.cff), [version history](CHANGELOG.md), and [checksums](SHA256SUMS) support attribution and reproducibility.

## Citation and archives

- **Hexagon:** Edgar Espinoza, *Uniform Bounds for Divisor Sums of Differences of Powers and Fixed-Support Integers*, Hexagon preprint [`hexagon:2612.09382v1`](https://<scrubbed-url-domain>/2612.09382v1) (2026).
- **Zenodo:** [DOI: 10.5281/zenodo.25690523](https://<scrubbed-url-domain>/10.5281/zenodo.25690523).
- **GitHub:** [Public repository](https://<scrubbed-url-domain>/MetaParcel/uniform-bounds-divisor-sums) and [v1.0.0 release](https://<scrubbed-url-domain>/MetaParcel/uniform-bounds-divisor-sums/releases/tag/v1.0.0).

The Hexagon identifier is not a DOI. The Zenodo DOI is retained from the repository's existing citation; its landing-page metadata has not been independently verified here.
