# Competitive programming

I started practicing on AlgoZenith in February 2024 and completed AlgoZenith Premium on March 31, 2025. I use this collection to compare C++ implementations, trace algorithms with diagrams and revisit problems from memory.

[Course certificate](https://maang.in/profile/knowgaurav/certificates/AZ24333911586567) · [AlgoZenith profile](https://maang.in/profile/knowgaurav) · [Study home](Study_Home.md)

## Start with a problem

| Problem | What to look for | Implementation |
| --- | --- | --- |
| [Cherry Pickup](topics/dynamic-programming/state-space-reduction/cherry-pickup/notes.md) | Two walkers take the same number of steps. That equality removes one coordinate from the DP state. | [C++](topics/dynamic-programming/state-space-reduction/cherry-pickup/solution.cpp) |
| [LFU cache](topics/data-structures/lfu-cache/dual-map-dll.md) | Frequency buckets order tied keys by recency. | [C++](topics/data-structures/lfu-cache/solution.cpp) |
| [Strongly connected components](topics/graphs/basics/strongly-connected-components/problem.md) | Compare Kosaraju’s two passes with Tarjan’s low-link values. | [C++](topics/graphs/basics/strongly-connected-components/solution.cpp) |
| [Rain Water](practice-sets/standard/set-01/rain-water/problem.md) | The lower of two surrounding barriers determines the water level. | [C++](practice-sets/standard/set-01/rain-water/solution.cpp) |
| [Mirror Array](topics/arrays/mirror-array/problem.md) | An even-width row exposes an off-by-one error in the original attempt. | [C++](topics/arrays/mirror-array/solution.cpp) |

## Browse the collection

The [study index](Study_Home.md) connects **241 problem folders**, 18 topic roadmaps and 28 technique guides. A practice exercise lives in its set and is linked from its topic. Some entries are study examples, judge-specific classes or work in progress.

| Practice track and sample | Folders here | Sets represented |
| --- | ---: | --- |
| [Minimal](practice-sets/minimal/set-01/sudoku-solver/problem.md) | 24 | 1–3 |
| [Standard](practice-sets/standard/set-01/rain-water/problem.md) | 34 | 1–5 |
| [Achiever](practice-sets/achiever/set-01/interleaved-strings/problem.md) | 10 | 1, 3–5 |

My AlgoZenith account recorded **487 problems solved** and **968 submissions** through December 2026. Those figures include exercises outside this repository and multiple attempts at the same problem. For work predating local version control, historical author dates come from matching personal submission records. Git records when those commits were added separately.

## Run and review

Most standalone examples use GNU C++17. Compile one source at a time. Judge classes and templates need a driver. For example, this command should print the row in reverse order.

~~~sh
g++ -std=gnu++17 -O2 topics/arrays/mirror-array/solution.cpp -o /tmp/mirror-array
printf '1\n1 4\n1 2 3 4\n' | /tmp/mirror-array
~~~

On macOS with Apple Clang, add `-Itools/compat` to the compile command for examples that include `bits/stdc++.h`. The example checker adds this flag automatically.

With Python 3.10 or later, run the following from the repository root.

- `python3 tools/check_examples.py` checks three examples against brute-force results. It uses GNU g++ by default and accepts a compiler path through `CXX`.
- `python3 tools/validate_vault.py` checks links, file names and tracking IDs. Install PyYAML in your Python environment first.
- `python3 tools/sync_to_anki.py` previews the Cherry Pickup cards offline. Only `--apply` contacts a local AnkiConnect instance.

For revision, open the repository root as an Obsidian vault and start with [Study Home](Study_Home.md). The [revision guide](docs/obsidian-plan.md) explains the optional desktop tracker. Keep personal review records backed up separately.

Some study notes and diagrams were prepared with AI assistance. Company scenarios are hypothetical practice prompts.
