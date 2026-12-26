# AlgoZenith Premium

I began studying competitive programming on AlgoZenith in February 2024 and completed the Premium course on March 31, 2025. This repository brings together my C++ solutions, study notes and diagrams from the course and the practice I continued afterward.

**Index** · [Course journey](#course-journey) · [Topics](#topics) · [Practice sets](#practice-sets) · [Statistics](#statistics) · [Running the code](#running-the-code) · [Certificate](#certificate)

## Course journey

**2024.** I started with arrays and range queries. One early lesson came from [Mirror Array](topics/arrays/mirror-array/problem.md). My loop went one step too far on even-length rows and swapped the middle pair back. A four-element test case made the mistake easy to see.

**2025.** By the time I completed the course in March, I was working on string matching, tries and dynamic programming on trees. After the course, I continued with number theory, combinatorics and more dynamic programming problems. In [Cherry Pickup](topics/dynamic-programming/state-space-reduction/cherry-pickup/notes.md), for example, moving two walkers in sync let me track three coordinates instead of four.

**2026.** I went back through my solutions and added diagrams and notes for revision. My [strongly connected components](topics/graphs/basics/strongly-connected-components/problem.md) notes compare [Kosaraju’s two passes](topics/graphs/basics/strongly-connected-components/kosaraju-algorithm.md) with [Tarjan’s stack](topics/graphs/basics/strongly-connected-components/tarjan-algorithm.md).

## Topics

Choose a topic below to see its problems in study order. Each problem opens a `problem.md` page with a link to `solution.cpp`. Where I kept more than one implementation, the alternatives are in `approaches/`.

| Area | Topics and problem counts |
| --- | --- |
| Arrays and strings | [Arrays](topics/arrays/README.md) (13) · [Strings](topics/strings/README.md) (10) · [Prefix sum](topics/prefix-sum/README.md) (13) |
| Searching and scanning | [Binary search](topics/binary-search/README.md) (1) · [Two pointers](topics/two-pointers/README.md) (4) · [Sliding window](topics/sliding-window/README.md) (12) |
| Counting and recursion | [Mathematics](topics/mathematics/README.md) (41) · [Bit manipulation](topics/bit-manipulation/README.md) (8) · [Recursion](topics/recursion/README.md) (9) |
| Data structures | [Linked lists](topics/linked-lists/README.md) (18) · [Data structures](topics/data-structures/README.md) (5) · [Trees](topics/trees/README.md) (11) · [Tries](topics/tries/README.md) (9) |
| Graphs and connectivity | [Graphs](topics/graphs/README.md) (13) · [Disjoint set union](topics/disjoint-set-union/README.md) (3) |
| Optimization | [Greedy](topics/greedy/README.md) (6) · [Sweep line](topics/sweep-line/README.md) (2) · [Dynamic programming](topics/dynamic-programming/README.md) (63) |

For a guided route, follow the [study plan](docs/study-plan.md). To look up a technique across problems, browse the [28 pattern guides](Study_Home.md#patterns).

## Practice sets

Select a set number to see its problem list. These 68 exercises also appear in the topic index above.

| Track | Sets in this repository | Problems |
| --- | --- | ---: |
| Minimal | [01](Study_Home.md#minimal--set-01) · [02](Study_Home.md#minimal--set-02) · [03](Study_Home.md#minimal--set-03) | 24 |
| Standard | [01](Study_Home.md#standard--set-01) · [02](Study_Home.md#standard--set-02) · [03](Study_Home.md#standard--set-03) · [04](Study_Home.md#standard--set-04) · [05](Study_Home.md#standard--set-05) | 34 |
| Achiever | [01](Study_Home.md#achiever--set-01) · [03](Study_Home.md#achiever--set-03) · [04](Study_Home.md#achiever--set-04) · [05](Study_Home.md#achiever--set-05) | 10 |

## Statistics

This repository contains **241 problem folders across 18 topics**, including study examples and work in progress. It also includes 17 alternative C++ implementations and 243 diagrams.

My [AlgoZenith profile](https://maang.in/profile/knowgaurav) shows **487 problems solved** through December 26, 2026. The account totals include problems outside this repository and practice after the course. Submissions include repeat attempts.

| Year | Active days | Submissions |
| --- | ---: | ---: |
| 2024 | 258 | 428 |
| 2025 | 189 | 326 |
| 2026 | 74 | 214 |
| **Total** | **521** | **968** |

<details>
<summary>View the activity calendar</summary>

![AlgoZenith submission activity by day from 2024 through 2026](docs/maang-activity.svg)

</details>

## Running the code

Most standalone solutions use GNU C++17. Compile one file at a time. For example, this command runs Mirror Array on a single row and prints `4 3 2 1`.

~~~sh
g++ -std=gnu++17 -O2 topics/arrays/mirror-array/solution.cpp -o /tmp/mirror-array
printf '1\n1 4\n1 2 3 4\n' | /tmp/mirror-array
~~~

On macOS with Apple Clang, add `-Itools/compat` for files that include `bits/stdc++.h`. Judge classes and templates need a driver.

<details>
<summary>Revision tools and checks</summary>

Open the repository root as an Obsidian vault and start with [Study Home](Study_Home.md). The [revision guide](docs/obsidian-plan.md) covers the optional desktop tracker.

Run these commands from the repository root with Python 3.10 or later.

- `python3 tools/check_examples.py` compares three solutions with brute-force results. Set `CXX` to select a compiler.
- `python3 tools/validate_vault.py` checks links, filenames and tracking IDs. Install PyYAML first.
- `python3 tools/sync_to_anki.py` previews the Cherry Pickup cards offline. Only `--apply` contacts AnkiConnect.

Some notes and diagrams were prepared with AI assistance. Company scenarios are hypothetical practice prompts.

</details>

## Certificate

[Verify the certificate on AlgoZenith](https://maang.in/profile/knowgaurav/certificates/AZ24333911586567)

![Gaurav Singh’s Certificate of Excellence for completing AlgoZenith Premium on March 31, 2025](docs/algozenith-premium-certificate.jpg)
