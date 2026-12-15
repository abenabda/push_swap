#!/usr/bin/env python3
"""Replay every emitted move independently; deterministic correctness/bench corpus."""
import argparse
from collections import Counter
import itertools
import json
from pathlib import Path
import random
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
OPS = ('sa', 'sb', 'ss', 'pa', 'pb', 'ra', 'rb', 'rr', 'rra', 'rrb', 'rrr')
RUNS = 0


def invoke(args):
    global RUNS
    RUNS += 1
    return subprocess.run([str(ROOT / 'push_swap'), *args], capture_output=True,
                          text=True, timeout=30)


def replay(values, operations):
    a, b = list(values), []
    for op in operations:
        assert op in OPS, ('unknown operation', op)
        if op in ('sa', 'ss') and len(a) > 1:
            a[0], a[1] = a[1], a[0]
        if op in ('sb', 'ss') and len(b) > 1:
            b[0], b[1] = b[1], b[0]
        if op == 'pa' and b:
            a.insert(0, b.pop(0))
        if op == 'pb' and a:
            b.insert(0, a.pop(0))
        if op in ('ra', 'rr') and len(a) > 1:
            a.append(a.pop(0))
        if op in ('rb', 'rr') and len(b) > 1:
            b.append(b.pop(0))
        if op in ('rra', 'rrr') and len(a) > 1:
            a.insert(0, a.pop())
        if op in ('rrb', 'rrr') and len(b) > 1:
            b.insert(0, b.pop())
    assert a == sorted(values) and not b, (values, a, b)


def check(values, selector, bench=False, grouped=False):
    args = [str(v) for v in values]
    if grouped:
        args = [' '.join(args)]
    args = ([selector] if selector else []) + (['--bench'] if bench else []) + args
    result = invoke(args)
    assert result.returncode == 0, (args, result.stderr)
    moves = result.stdout.splitlines()
    assert not moves or result.stdout.endswith('\n')
    replay(values, moves)
    if not bench:
        assert result.stderr == '', result.stderr
    else:
        metrics = dict(re.findall(r'^\[bench\] (\w+): (.+)$', result.stderr, re.M))
        assert len(metrics) == 14, metrics
        counts = Counter(moves)
        assert int(metrics['total']) == len(moves)
        assert all(int(metrics[op]) == counts[op] for op in OPS)
        name = 'simple O(n^2)' if selector == '--simple' else 'medium O(n*sqrt(n))'
        assert metrics['strategy'] == name
        inversions = sum(x > y for i, x in enumerate(values) for y in values[i+1:])
        pairs = len(values) * (len(values) - 1) // 2
        percent = 100 * inversions / pairs if pairs else 0
        assert abs(float(metrics['disorder'][:-1]) - percent) <= 0.005001
    if list(values) == sorted(values):
        assert not moves
    return len(moves)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    rng = random.Random(4242)
    summary = {}
    for selector in ('--simple', '--medium'):
        start = RUNS
        for n in range(1, 7):
            for values in itertools.permutations(range(n)):
                check(values, selector)
        summary[selector + ' exhaustive 1..6'] = RUNS - start
        start = RUNS
        for _ in range(300):
            n = rng.randint(1, 80)
            check(rng.sample(range(-100000, 100000), n), selector, bench=True)
        for n in (1, 2, 3, 5, 10, 99, 100, 101, 499, 500, 501, 1000):
            for values in (list(range(n)), list(range(n))[::-1],
                           list(range(1, n)) + [0],
                           list(range(0, n, 2)) + list(range(1, n, 2))):
                check(values, selector, bench=True)
        check([-2147483648, 2147483647, 0, -1, 1], selector, True, True)
        summary[selector + ' randomized/edge'] = RUNS - start
    start = RUNS
    for selector in ('', '--simple', '--medium'):
        for invalid in ('', ' ', '1 1', 'one', '2147483648', '-2147483649',
                        '+', '-', '1 2x', '9' * 1000, '--unknown'):
            result = invoke(([selector] if selector else []) + [invalid])
            assert result.returncode != 0 and result.stdout == '' and result.stderr == 'Error\n'
    for flags in (['--simple', '--medium'], ['--complex'], ['--adaptive']):
        result = invoke(flags + ['2', '1'])
        assert result.returncode != 0 and result.stdout == '' and result.stderr == 'Error\n'
    for flags in (['--simple'], ['--medium'], ['--bench']):
        result = invoke(flags)
        assert result.returncode != 0 and not result.stdout and result.stderr == 'Error\n'
    result = invoke([])
    assert result.returncode == 0 and not result.stdout and not result.stderr
    check([4, 1, 3, 2], '', bench=True)
    for selector in ('--simple', '--medium'):
        result = invoke(['3', selector, '--bench', '1 2'])
        assert result.returncode == 0
        replay([3, 1, 2], result.stdout.splitlines())
        check([1, 0], selector, True)
    summary['CLI/error/default checks'] = RUNS - start
    benchmarks = {}
    # Identical permutations for both strategies; a distinct stable seed per size.
    for n in (100, 500):
        samples = random.Random(20261215 + n)
        corpus = [samples.sample(range(-1000000, 1000000), n) for _ in range(100)]
        for selector in ('--simple', '--medium'):
            counts = [check(values, selector) for values in corpus]
            benchmarks[f'{selector} n={n}'] = {
                'trials': len(counts), 'min': min(counts),
                'mean': sum(counts) / len(counts), 'max': max(counts),
                'pass_threshold': 2000 if n == 100 else 12000,
                'under_threshold': sum(c < (2000 if n == 100 else 12000) for c in counts)}
    report = {'correctness': summary, 'benchmarks': benchmarks,
              'total_process_runs': RUNS, 'status': 'PASS'}
    print(json.dumps(report, indent=2))
    if args.report:
        args.report.write_text(json.dumps(report, indent=2) + '\n')


if __name__ == '__main__':
    main()
