import sys
import random
import subprocess
from pathlib import Path

import os
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
build = TemporaryDirectory()
CXX = os.environ.get('CXX', 'g++')
OUT = Path(build.name)
includes = ['-I', str(ROOT / 'tools/compat')] if sys.platform == 'darwin' else []

SOURCES = {
    'max_sum_path': ROOT / 'topics/dynamic-programming/tree-dp/max-sum-path/solution.cpp',
    'mirror_array': ROOT / 'topics/arrays/mirror-array/solution.cpp',
    'rain_water': ROOT / 'practice-sets/standard/set-01/rain-water/solution.cpp',
}

for name, source in SOURCES.items():
    subprocess.run([CXX, *includes, '-std=gnu++17', str(source), '-O2', '-o', str(OUT / name)], check=True)

rng = random.Random(204817)

def run(name, data):
    p = subprocess.run([str(OUT / name)], input=data, text=True, capture_output=True, check=True, timeout=10)
    return p.stdout.split()

# Each expected value is the greatest sum of a simple path that includes vertex u.
def brute_tree_path(n, edges, weights):
    graph = [[] for _ in range(n)]
    for u, v in edges:
        graph[u].append(v)
        graph[v].append(u)
    result = []
    for target in range(n):
        best = None
        for start in range(n):
            stack = [(start, -1, weights[start], start == target)]
            while stack:
                node, parent, total, includes = stack.pop()
                if includes:
                    best = total if best is None else max(best, total)
                for nxt in graph[node]:
                    if nxt != parent:
                        stack.append((nxt, node, total + weights[nxt], includes or nxt == target))
        result.append(best)
    return result

for case in range(110):
    n = rng.randint(1, 11)
    edges = [(v, rng.randrange(v)) for v in range(1, n)]
    weights = [rng.randint(-12, 15) for _ in range(n)]
    lines = [str(n)] + [f'{u+1} {v+1}' for u, v in edges] + [' '.join(map(str, weights))]
    got = list(map(int, run('max_sum_path', '\n'.join(lines) + '\n')))
    expected = brute_tree_path(n, edges, weights)
    assert got == expected, (case, n, edges, weights, expected, got)

# Matrix mirroring is row-wise reversal, including odd widths and empty-sized dimensions avoided by constraints.
cases = []
expected = []
for _ in range(160):
    n, m = rng.randint(1, 7), rng.randint(1, 8)
    matrix = [[rng.randint(-100, 100) for _ in range(m)] for _ in range(n)]
    cases.append((n, m, matrix))
    expected.extend(x for row in matrix for x in row[::-1])
data = [str(len(cases))]
for n, m, matrix in cases:
    data.append(f'{n} {m}')
    data.extend(' '.join(map(str, row)) for row in matrix)
got = list(map(int, run('mirror_array', '\n'.join(data) + '\n')))
assert got == expected, ('mirror_array', expected[:30], got[:30], len(expected), len(got))

# Compare trapped water against independent per-index left/right maxima.
heights_cases = [[rng.randint(0, 30) for _ in range(rng.randint(1, 25))] for _ in range(220)]
expected = []
for h in heights_cases:
    total = 0
    for i, x in enumerate(h):
        total += max(0, min(max(h[:i+1]), max(h[i:])) - x)
    expected.append(total)
data = [str(len(heights_cases))]
for h in heights_cases:
    data.extend([str(len(h)), ' '.join(map(str, h))])
got = list(map(int, run('rain_water', '\n'.join(data) + '\n')))
assert got == expected, ('rain_water', expected, got)

print('PASS: max_sum_path (110 random trees); mirror_array (160 random matrices); rain_water (220 random arrays)')
