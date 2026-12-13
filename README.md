# Four parallel CHSH games and quantitative gaps in XOR games

[Four-copy proof and finite strategies](preprint/finite.pdf) · [Quadratic gap theorem](preprint/main.pdf) · [Lean](lean/Pruning.lean)

## Four games at once

The optimal classical probability of winning all four simultaneous CHSH games is **100/256 = 25/64**. Each player sees all four local question bits before answering. A product of two two-game strategies attains the bound. The upper certificate rules out every strategy with 101 or more wins. [Araújo, Hirsch and Quintino, page 9](https://quantum-journal.org/papers/q-2020-10-28-353/pdf/#page=9) report 100 as a lower bound.

The integer search assigns one row of Alice's answer table at a time. Bob's best column counts bound the score already available. A deficit estimate limits the gains still possible on the unfinished rows. The three replays use the same basic estimate.

| Run | Starting sets | Search nodes |
| --- | ---: | ---: |
| With symmetry and degree bounds | 294 | 1,815,133 |
| Without subset symmetry | 50,643 | 346,875,011 |
| Without the maximum degree restriction | 294 | 48,505,331 |

The second part of the finite paper gives deterministic strategies at lengths 9 to 12 with 31,350, 101,000, 317,573 and 1,031,732 winning pairs respectively. All four improve on independent groups of two and three games. Their optimality is open here.

### Reproduce the finite results

Run from the project root with a C++17 compiler and Python 3.10 or later. The Python replay uses only the standard library. The optional compiler flag `-fopenmp` parallelizes the searches over starting sets.

```sh
g++ -O3 -std=c++17 preprint/experiments/four.cpp -o /tmp/chsh-four
/tmp/chsh-four
/tmp/chsh-four --plain
/tmp/chsh-four --all
python3 preprint/experiments/lower.py
cd lean
lake exe cache get
lake --wfail build
```

Lean 4.24.0 and pinned Mathlib verify the column inequality, its finite-table sum, the row cap and the 100-win example. The reduction to normalized strategies and the exhaustive C++ search remain outside Lean.

## Quantitative comparison for XOR games

[Ambainis, Section 5](https://arxiv.org/abs/2608.16439v1) asks whether a universal positive fraction of the gap between the classical value $\omega$ and the entangled value $\omega^*$ survives the two-sided vector relaxation $V$ defined in Section 3.1 of that preprint. At each question the two answer vectors must be nonnegative and have disjoint supports.

**The answer is negative. The optimal universal exponent is two.** For every finite XOR game we prove

$$
\omega^*-V\ge\frac{(\omega^*-\omega)^2}{17}.
$$

The constant may admit improvement. The proof compares the signed vectors used by the quantum strategy with the unsigned vectors used for classical correlated sampling.

## A family that forces the exponent

For the chained Bell game on a cycle of $N=2m$ vertices, one edge requires unequal answers and all others require equal answers. We obtain

$$
\omega=1-1/N,\qquad V=\cos(\pi/(N+1)),\qquad
\omega^*=(1+\cos(\pi/N))/2.
$$

The classical gap is of order $1/N$ and the relaxation gap is of order $1/N^2$. Deleting a losing edge gives a path, whose leading eigenvector supplies the optimal weights.

For actual parallel play, correlated sampling from products of these squared weights and a Fourier estimate give a classical all-wins probability of at least

$$
\frac{V^n}{2\pi e(1+\sqrt{2n(1-V)/V})}.
$$

This also excludes a universal linear comparison for the asymptotic classical value. Earlier [XOR rounding theorems](https://ishay-haviv.github.io/papers/roundpar_proc.pdf) already imply that qualitative consequence. The quadratic lower bound above concerns $V$ only. Section 5 gives a separate finite construction for CHSH with a prescribed number of losses.

## Scope

The paper distinguishes the two-sided disjoint-support relaxation from the [one-sided collision norm of Dinur and Steurer](https://arxiv.org/abs/1305.1979). Their values differ already for CHSH. None of the arguments assumes that the two quantities coincide or that $V$ upper bounds the actual all-wins rate. The proofs in the quadratic gap paper are analytic.

Both papers are AI-generated research drafts without peer review. We make no claim of publication priority.
