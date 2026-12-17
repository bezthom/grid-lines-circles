"""Check the supplied configurations with integer arithmetic, Python 3.9+."""
from collections import Counter
from itertools import combinations
from pathlib import Path
from sys import argv

root = Path(__file__).resolve().parent


def read(line):
    return tuple(tuple(map(int, point.split(':'))) for point in line.split())


def encode(s):
    return ' '.join(f'{x}:{y}' for x,y in s)


def images(s, n):
    for swap in (False, True):
        for flip_x in (False, True):
            for flip_y in (False, True):
                yield tuple(sorted((n-1-x if flip_x else x, n-1-y if flip_y else y)
                                   for a,b in s for x,y in [(b,a) if swap else (a,b)]))


def check(s, n, k):
    assert len(s) == len(set(s)) == k
    assert all(0 <= x < n and 0 <= y < n for x,y in s)
    # Choose one fixed base point. Two other vectors with zero cross
    # product give a collinear triple. For circles, invert around the
    # base point, sending v to v/|v|^2. The inverted points must have
    # distinct directions as seen from each inverted reference point.
    for i, (x,y) in enumerate(s):
        vec = [(a-x,b-y) for a,b in s[i+1:]]
        for (u,v),(r,t) in combinations(vec, 2):
            assert u*t != v*r
        for j,(u,v) in enumerate(vec):
            norm = u*u + v*v
            rays = []
            for a,b in vec[j+1:]:
                other = a*a + b*b
                rays.append((a*norm-u*other, b*norm-v*other))
            for (p,q),(r,t) in combinations(rays, 2):
                assert p*t != q*r


def main():
    reps = set()
    for line in (root/'orbits9.txt').read_text().splitlines():
        s = read(line)
        check(s,9,15)
        orbit = set(images(s,9))
        assert s == min(orbit) and len(orbit) == 8 and s not in reps
        reps.add(s)
    assert len(reps) == 288
    empty = Counter(18 - len({x for x,y in s}) - len({y for x,y in s}) for s in reps)
    assert empty == {0:103, 1:130, 2:55}
    sizes = {}
    for line in (root/'examples.txt').read_text().splitlines():
        n,k,points = line.split(maxsplit=2)
        check(read(points),int(n),int(k))
        sizes[int(n)] = int(k)
    assert sizes == {4:6, 5:8, 6:10, 7:12, 8:14, 9:15, 10:17, 11:19}
    print('Checked 288 distinct orbits of size eight, and all example sets.')
    if len(argv) == 2:
        seen = set()
        for line in Path(argv[1]).read_text().splitlines():
            s = tuple(sorted(read(line)))
            check(s,9,15)
            assert s not in seen and min(images(s,9)) in reps
            seen.add(s)
        assert len(seen)==2304
        print('All 2304 labelled configurations checked individually.')


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Run without -O to enable assertions.')
    main()
