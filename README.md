# Uniform Bounds for Divisor Sums of Differences of Powers and Fixed-Support Integers

**Edgar Espinoza · Research direction and coordination** · [ORCID](https://orcid.org/0009-0003-9145-9019) · Version 1.0.0-rc.2 https://doi.org/10.5281/zenodo.25690523

[Read the paper](source/P37_HEXAGON_MANUSCRIPT_V2.pdf) · [TeX](source/P37_HEXAGON_MANUSCRIPT_V2.tex) · [Bibliography](source/P37_PUBLICATION_REFERENCES_V2.bib) · [Claim register](J3_P37_CORRECTED_CLAIM_REGISTER_V1.json)

For distinct coprime positive integers supported on a fixed finite nonempty set of primes, the gcd of the absolute prime valuations of $A/B$ controls the reciprocal divisor sums of both $|A-B|$ and $A+B$. If the gcd is $m$, the common bound has order at most $m/\varphi(m)$, uniformly in the heights. For $2^n-3$ the gcd is always one. The paper also treats fixed shifts, optimal joint growth of the two signs and the distribution on moving progressions.

The fixed-support argument uses [Cureton–Thorner, v2](https://hexagonmath.org/2610.00200v2) and [Frei–Sofos–Widmer, v2](https://arxiv.org/abs/2610.18491v2). Section 4 states the exact imports and the weaker prime-level premise sufficient for the main bound. The paper does not use the separate external critical-line claim.

## Verification and scope

This is predominantly AI-generated mathematical work under human research direction. It underwent AI-led research, theorem extraction, adversarial review and adjudication. It has received no independent human mathematical verification. No proof-assistant certification of this paper or claim of worldwide priority is made. See [mathematical provenance](docs/Provenance.md).

Proposition 7 proves a strict lower bound of 1.620468979990899425 on an odd progression. The [numerical supplement](docs/Numerical-supplement.md) separates computations repeated in this edition from later reported values. Exact suprema remain open.

## Reproduce the paper

Use a clean copy. The reference build used pdfTeX 1.40.26 and BibTeX 0.99d from TeX Live 2025/dev with Latin Modern. Standard LaTeX packages are listed in the source. The build runs locally without shell escape or a network connection. With a different TeX installation, font or package revisions can affect the PDF digest.

```sh
sha256sum -c SHA256SUMS
sh scripts/build.sh
sha256sum -c SHA256SUMS
sh scripts/replay.sh quick
OMP_NUM_THREADS=6 sh scripts/replay.sh full
```

The quick replay uses Python 3.10 or later with the standard library. It verifies all 126,612 prime powers, evaluates the stored totals with exact arithmetic and runs small checks. The full replay adds the four prime enumerations in the paper and the five short supplementary windows. It needs GNU C++17 with 128-bit integer arithmetic and OpenMP. It may take several minutes or longer. The comparison fails on the first differing result. With optional SymPy installed, run `python3 scripts/sample.py` as a second check on the five short windows.

The stand-alone [Hexagon source](release/HEXAGON_SOURCE.zip) contains exactly the TeX and BibTeX files at its root. Compile the manuscript stem using pdfLaTeX, BibTeX and two more pdfLaTeX runs. For the complete computational certificate retain this repository's directory structure.

## Files and citation

- [Progression residues](data/crt.tsv) use columns prime, prime power and exponent residue. [Target powers](data/powers.tsv) use prime and exponent. Both are headerless.
- [Base check](results/base.json), [first range](results/extension.tsv), [second range](results/upper.tsv), [two restricted ranges](results/pairs.tsv) and [exact arithmetic](results/check.json) are the outputs supporting Proposition 7.
- [Later windows](results/later-sample.tsv) record sample calculations only.
- [CITATION.cff](CITATION.cff) describes the citable work. [Version history](CHANGELOG.md) records the content of this version. The private clearance record describes the intended terms.

No publication identifier is presumed. The revised manuscript has contributor approval. The private package grants no license. The PDF has four companion paths that resolve from source/ after extraction. A detached copy may have unavailable links.
