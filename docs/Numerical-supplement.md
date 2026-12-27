# Numerical evidence for the shifted sequence

Write $F(n)=\sigma(2^n-3)/(2^n-3)$ for $n\ge2$. Let $M_0$ and $M_1$ denote its even and odd suprema and $M_*=\max(M_0,M_1)$. The estimates below concern suprema. No ordinary exponent attains one, by §10.1 of the paper.

## What the paper proves by computation

Proposition 7 proves $M_1>1.620468979990899425$. All four ranges in the proof were enumerated in preparing this version. The computations are separable from every qualitative theorem. The check of the first 126,612 simultaneous prime powers uses the complete witness tables. Its inputs consist only of integers. The first extension adds 2,443,298 primes. The remaining three ranges add 1,188,631,747.

The transfer step is worth isolating. With $n\equiv s_m\bmod m$ already forced, $p$ a fresh prime and $q=mp+1$ prime, require $2^m<q$ and $2^{s_mp}=3^p\bmod q$. As shown in §10.2 this allows one residue modulo $p$ that forces $q$ into the value. The first eligible cofactor consumes the coordinate. This rule also applies when a previous stage already counted the prime. In the ranges below $p$ is always the largest prime divisor of $q-1$. CRT gives one common progression because the coordinates are distinct.

## Larger lower bounds in the research record

The following increments are reported totals from earlier AI-reviewed computations. Their full enumerations were **not rerun** for this edition. We verified the Taylor arithmetic and independently checked five short windows. These entries document the evidence for further improvements. They are outside Proposition 7.

Each row sums $\lfloor10^{18}/(q+1)\rfloor$ over newly credited primes. Bounds on $p$ are in billions and intervals are open on the left.

| Range | Cofactors | New primes | Integer sum |
|---|---|---:|---:|
| (6.4, 64] | 2, 4, 6, 10, 14, 18, 20, 22, 24 | 152,518,794 | 689,828,219,305,087 |
| (64, 256] | 4 | 181,772,475 | 332,049,251,770,367 |
| (256, 1280] | 4 | 865,047,882 | 345,031,703,356,480 |
| (1280, 3840] | 2 | 2,028,323,148 | 438,219,897,197,118 |
| (64, 102.4] | Further extension below | 69,502,180 | 82,500,913,371,903 |

The first row respects reservations by cofactor 2 through 1,280 billion and cofactor 4 through 25.6 billion. The second and third rows need no separate subtraction for cofactor 2 because primality forces $p\equiv1\bmod3$ for cofactor 4 and $p\equiv2\bmod3$ for cofactor 2. In the final row use the ordered lists $(4,18,22,24)$, $(14,18,20,24)$, $(4,6,10,24)$ and $(2,6,20,24)$ at residues $1,5,7,11\bmod12$, respectively. Successes at 2 and 4 block a coordinate and earn no new credit.

With the first four increments the total added score after the $1.609626904348732946$ floor is $8518314530235751$ units, including the paper's three later ranges. Thus with $E_{10}(x)=\sum_{j=0}^{10}x^j/j!$ the exact computation gives

$$
\left\lfloor1609626904348732946\,E_{10}(8518314530235751/10^{18})\right\rfloor=1623396777387435500.
$$

This is the accepted strict lower floor **1.623396777387435500** from the larger study. The last row, conditional on the inherited progression, reservations and scores, changes the numerator in the argument of $E_{10}$ to $8600815443607654$ and gives **1.623530714629231390**. The earlier classification of this last step as conditional is retained.

The optional reference program [later.cpp](../scripts/later.cpp) implements the five ranges. Its default uses the first 200,000 integers of each range. The [second implementation](../scripts/sample.py) independently checks those windows with SymPy. Passing the argument `full` to the compiled program requests the very large enumeration. Its prime cutoff 2,800,000 exceeds the square root of the largest candidate. It takes substantially more computation than replaying the paper.

## Upper estimates and their dependencies

The following table records prior adjudicated estimates. This package supplies neither the complete finite head scans nor the analytic interval certificates for them. They are reported comparisons, not upper-bound theorems proved by the release. In particular the paper's proof of boundedness alone has no stated small constant.

| Basis | Even ceiling | Odd ceiling | Scope |
|---|---:|---:|---|
| Earlier prime counting and explicit schedules | < 4.637 | < 4.643 | Accepted initial schedules |
| Revised finite head and long intervals | ≤ 3.495809776348 | ≤ 3.643166376272 | Accepted strip basis |
| Same study with external critical-line input | ≤ 1.798488419958294 | ≤ 1.868137945862482 | Accepted only with that expanded basis |
| Further finite-head correction | ≤ 3.491049630215 | ≤ 3.640896703497 | Conditional on that head and the full inherited strip calculation |
| Further correction with critical line | ≤ 1.796039468716 | ≤ 1.866974106115 | Conditional on that head, the inherited calculation and the critical-line premise |

The strip calculations import [Cureton and Thorner, v2, Theorem 1.1](https://hexagonmath.org/pdf/2610.00200v2) and [Bennett, Martin, O’Bryant and Rechnitzer, Theorem 1.2](https://personal.math.ubc.ca/~andrewr/pubs/EBPAP.pdf) for reduced classes, using the bound $x/(840\log x)$ for the error in $\theta(x;q,a)$ when $3\le q\le10^4$ and $x\ge8\cdot10^9$. They depend also on the specified finite optimizations, explicit formulas and schedules. Substitution of a different head requires its own compatible remainder.

The expanded basis invokes the separately reported [OpenAI all-number-field declaration](https://github.com/openai/math/blob/0a7d702ba75db81ba09de7600adeefcd637588c1/lean/OAI/NumberTheory/ExtendedRiemannHypothesis/FormalConjectures.lean#L221-L262). The precise sufficient premise for the earlier expanded row is that for each $n\ge2$, each seed $(a,b)$ in its finite and infinite centre expansions, every squarefree $v$ coprime to 6 arising as an lcm in the corresponding sieve square and every $j\mid v$, all open-strip zeros of the Dedekind zeta function of $\mathbb Q(\zeta_{av},(3/2^n)^{1/(bj)})$ lie on the critical line, at all heights. The universal statement is sufficient for all these fields. The [external comparison record](https://math.mit.edu/~drew/erh/index.html) concerns formal statements. We did not rerun the kernel or independently check complete proof exports. The fixed strip by itself supplies no critical-line conclusion. No comparison with two is inferred here from that strip. No projected finite maximum or shifted-prime supply conjecture is used in the paper.
