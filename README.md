# Fifteen points on a 9×9 grid

How many points can you mark on an $n$ by $n$ square grid if no three may lie on a line and no four may lie on a circle? [TheoremDB P2428](https://theoremdb.org/statements/P2428/) asks whether the maximum is $2n-2$ for every $n\ge4$.

**The first counterexample is $n=9$.** The formula predicts 16. Two exhaustive searches find zero sets of 16 and exactly 2,304 sets of 15. Since deleting a point preserves both rules, this also excludes every larger size.

Here are three optimal placements. Rotations and reflections count as the same pattern in the figure.

![Of the 288 patterns, 103 use every row and column, 130 miss one row or column, and 55 miss one of each.](examples.svg)

## Results

The grid is $\{0,\ldots,n-1\}^2$. Circles may have arbitrary real centers and radii. All lines count, including slopes other than horizontal, vertical and diagonal.

| Grid side | Predicted | Maximum | Size ruled out | Calls in row search at that size |
|---:|---:|---:|---:|---:|
| 4 | 6 | 6 | 7 | 187 |
| 5 | 8 | 8 | 9 | 886 |
| 6 | 10 | 10 | 11 | 5,434 |
| 7 | 12 | 12 | 13 | 27,261 |
| 8 | 14 | 14 | 15 | 152,613 |
| 9 | 16 | **15** | 16 | 4,807,593 |
| 10 | 18 | **17** | 18 | 30,800,393 |
| 11 | 20 | **19** | 20 | 187,485,891 |

Each line of [examples.txt](examples.txt) gives the side, size and points as x:y pairs. For example, a 15-point placement is

```text
(0,0) (1,0) (1,1) (2,1) (6,2) (8,2) (8,3) (0,4)
(6,4) (3,5) (3,6) (5,6) (2,7) (5,8) (7,8)
```

## Reproduce the computation

Use a POSIX shell, Python 3.9+ and a C++17 compiler supporting unsigned 128-bit integers and GCC bit builtins. No solver or Python packages are needed. Run from the repository root.

```sh
python3 check.py          # Verify examples and all 288 representatives
sh reproduce.sh           # Enumerate 15-point sets and exclude 16 twice
sh reproduce.sh extended  # Also reproduce all other upper bounds in the table
```

To repeat the second program's count of 15-point sets separately, run

```sh
g++ -O3 -std=c++17 audit.cpp -o audit
./audit 9 15              # Expected output is 9 15 2304
```

The Python checks alone establish the lower bounds. The upper bounds depend on completing the exhaustive searches. The extended script runs the row search for all eight upper bounds and the independent column search at size 16 on the 9×9 grid.

## Why the searches cover every set

**Row search.** [search.cpp](search.cpp) numbers sites by $yn+x$. For each pair, it records every later site with zero signed triangle area. For each noncollinear triple, it records every later site for which the four rows $(x,y,x^2+y^2,1)$ have zero determinant. This is the circle test because the first three points determine a unique circle, whose equation is linear in those four entries.

After each insertion, the search removes the newly forbidden sites using the new point with every earlier point and every earlier pair. Other forbidden sites were already removed. Thus a site is excluded by geometry exactly when adding it would violate one of the rules.

Every row contributes zero, one or two points, tried in increasing site order. This gives each set a unique path. For each remaining row, the maximum contribution is the smaller of two and the available site count. For each column it is the smaller of the remaining column capacity and the available site count. Each sum separately bounds the number of additions. A branch ends if either bound is too small or the target has been met.

**Column search.** [audit.cpp](audit.cpp) builds complete lines through pairs and circles through triples. It solves the two perpendicular bisector equations for a center $(X/W,Y/W)$ and compares squared distances after multiplying by $W^2$. Every relevant shape is stored once, using its first two or three sites in column order. Each shape blocks its remaining sites when it reaches capacity, two for a line or three for a circle. Backtracking reverses the counts.

At each step the search takes the pending column with the fewest unblocked sites, breaking ties by index. It tries each legal subset of at most two sites that leaves enough capacity in the other columns. The deterministic choice of column gives a unique path for any completion. Both programs use integer geometry and neither reduces the search by symmetry.

**Witness check.** [check.py](check.py) tests triples by cross products. For each quadruple it translates one point to the origin and inverts the other three by $v\mapsto v/\|v\|^2$. A circle through the origin has equation $\|v\|^2=a\cdot v$, so the three images would lie on a line. The checker clears denominators and tests this with integers.

## Why every pattern has eight orientations

In fact, any valid set of odd size at least five has no nonidentity symmetry of the square.

* Under a half-turn, all points except the grid center occur in pairs. An odd invariant set must therefore contain the center. The center and any pair would be collinear. A quarter-turn would imply a half-turn.
* A reflection fixes at most two points on its axis. There must be at least two reflected pairs. If they have the same midpoint, all four lie on one line perpendicular to the axis. Otherwise take one point from each pair. The perpendicular bisector of their segment intersects the axis because their projections onto the axis differ. That intersection is equidistant from all four points.

Consequently the 2,304 sets give $2304/8=288$ distinct patterns. [orbits9.txt](orbits9.txt) stores the lexicographically least sorted list of coordinate pairs in each orbit. The checker also verifies the three counts in the figure.

## Context and scope

TheoremDB records [the 8×8 computation](https://theoremdb.org/records/ngg-artifact-order-8-cpsat/) and [a timed-out search for 16 on the 9×9 grid](https://theoremdb.org/records/ngg-attempt-order-9/). For asymptotic results on the same restrictions, see Zichao Dong and Zijian Xu, [Large grid subsets without many cospherical points](https://arxiv.org/abs/2506.18113), Theorem 3 in dimension two. The proposed exact formula here comes from the database question.

These are finite, AI-assisted computational results. They resolve the stated yes-or-no question subject to checking the computation. The general growth of the maximum remains a separate question. This work has not been peer reviewed and makes no claim of priority.
