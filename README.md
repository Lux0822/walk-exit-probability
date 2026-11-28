# Walk Exit Probability

A walker starts at `S` on a rectangular map. At each step it chooses uniformly among the passable cells immediately north, west, east and south. The walk ends at the first visit to either exit. The program computes the probability of reaching `A` first, using independent Monte Carlo trials and a deterministic solution of the first-step equations.

## Build and test

Use CMake 3.24 or later, Ninja and a C++17 compiler. On Windows use a Visual Studio Developer PowerShell. The first test build downloads Catch2 3.8.1 and checks the SHA-256 digest in `tests/CMakeLists.txt`. Use `-DBUILD_TESTING=OFF` for an application-only build.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

GitHub Actions runs the tests in regular and instrumented Linux builds. To reproduce the AddressSanitizer and UndefinedBehaviorSanitizer checks with GCC or Clang on Linux:

```sh
cmake -S . -B build-san -G Ninja -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build-san
ctest --test-dir build-san --output-on-failure
```

## A corridor you can solve on paper

```text
AS..B
```

Number the five cells from 0 to 4. The probability of hitting A is 1 at cell 0 and 0 at cell 4. Each interior value is the mean of its two neighbors, so consecutive differences are constant. The field is therefore 1, 0.75, 0.5, 0.25, 0. The walker starts at cell 1.

```sh
./build/walk compare examples/corridor.map --trials 10000 --seed 42
./build/walk reference examples/courtyard.map
./build/walk simulate examples/courtyard.map --trials 20000 --seed 7
```

On Windows the executable is `build/walk.exe`. In one Windows run the corridor produced 7,502 hits at A out of 10,000 trials. The estimate was 0.7502, the 95% Wilson interval was [0.74162, 0.75859], and the reference was 0.75. With the same executable, seed and arguments the sample is reproducible. Different C++ standard libraries may map the random engine output to neighbor indices differently.

## Maps and modes

Use one character per cell, with an equal number of cells on each line. Include exactly one start (`S`), one exit of each kind (`A`, `B`), open cells (`.`) and optional walls (`#`). Rows cannot be blank. A boundary or wall removes that move from the choice set. A dead end forces a return on the next step. Either exit can be inaccessible, provided at least one is reachable from the start.

| Mode | Output |
| --- | --- |
| `simulate MAP` | Trial and hit counts, total steps, seed, estimated probability and Wilson interval |
| `reference MAP` | Start probability, conjugate-gradient iterations and Euclidean residual norm |
| `compare MAP` | Both reports and the absolute difference between the two probabilities |

Simulation options are `--trials` (default 10,000), `--seed` (42) and `--budget` (100,000,000 total moves). All accept unsigned integers. The trial count must be positive. If the step budget runs out the simulation fails as a whole. Discarding slow, unfinished walks could bias the estimate. Run `walk --help` for the command syntax.

## Mathematics

**Monte Carlo.** Each completed walk contributes one Bernoulli observation. For a true exit probability $p$ and $n$ independent walks, the estimate is the fraction ending at A and its standard deviation is $\sqrt{p(1-p)/n}$. Four times as many walks halve that standard deviation. An individual run can still move farther from the reference. The program reports a two-sided 95% Wilson score interval, which retains a nonzero width even when every walk ends at the same exit. [Wilson interval formula](https://www.itl.nist.gov/div898/handbook/prc/section2/prc241.htm)

**Harmonic reference.** Let $u_i$ be the probability of reaching A first from cell $i$, and let $d_i$ be the number of possible moves. Conditioning on the first step gives the following equation for each reachable transient cell:

$$
d_i u_i - \sum_{j\text{ transient},\, j\sim i} u_j
= \#\{j\sim i : j=A\}.
$$

The diagonal counts all legal moves. Exit A contributes its boundary value 1 to the right-hand side, while B contributes 0. Traversal stops at exits so disconnected rooms cannot introduce unconstrained unknowns. The resulting Dirichlet matrix is symmetric positive definite: its quadratic form sums squared differences across internal edges and squared values at edges adjacent to exits. Zero energy forces a constant across the connected interior and forces that constant to zero at an exit edge.

Conjugate gradients evaluates matrix-vector products from the neighbor lists. It recomputes the actual residual before accepting convergence. The default stopping criterion is an absolute Euclidean residual of at most $10^{-10}$, with a limit of 20,000 iterations. The residual measures how closely the equations are satisfied. The Monte Carlo interval describes sampling uncertainty.

## Design

```mermaid
classDiagram
    class Command {
        <<interface>>
        +run(Grid, output) double
    }
    Command <|-- Sample
    Command <|-- Reference
    Command <|-- Compare
    Compare *-- Sample
    Compare ..> Reference
    Sample ..> Grid
    Reference ..> Grid
```

- **Command and Factory.** `make_command` turns the mode name into a command owned by a `std::unique_ptr`. The CLI handles file and argument errors in one place. Without the factory the CLI would need the concrete command types. The comparison command reuses the same reports and calculations as the standalone modes.
- **Strategy and dependency injection.** The simulator receives a `StepPicker` that maps a neighbor count to a legal index. Production uses a seeded Mersenne Twister. Tests inject a scripted picker to exercise repeated visits, forced moves and budget exhaustion exactly. Constructing the generator inside the walk loop would couple these tests to random trajectories.
- **RAII.** The command pointer owns its selected implementation, an input stream owns the map file, and vectors own the grid and solver workspace. Destruction releases these resources on success and on exceptions.

## Verification and limits

CTest discovers 70 Catch2 cases and two CLI smoke suites. Tests cover parsing, graph topology, seeded and scripted walks, Wilson endpoints, the analytic corridor, the discrete maximum principle, reflection, rotation, complementarity under exit exchange, residuals and comparison on a two-dimensional map. The CLI tests run the executable and check output, diagnostics and exit status.

Maps may contain up to 10,000 cells including walls. The graph and numerical workspace use linear storage in the number of map cells. Each reference iteration takes linear time; narrow passages can require more iterations. Monte Carlo work scales with the total number of moves, which may vary substantially between maps. Movement is unbiased and four-directional, and both exits remain absorbing throughout a run.
