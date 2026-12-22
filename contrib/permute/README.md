# Permuter with a smooth judge (2r-pty9)

`automut.py` ranks a rewrite by the bytes that differ, and only while the size is right. Here the measure is the aligned
instruction difference: 10 for each missing or extra instruction, 1 for each instruction whose registers or numbers differ,
0 for EQUAL. So progress shows while the sizes still differ, and small steps can be stacked.

- `score_all.py OUT.jsonl`: the score of every open attempted function (`[va, score, source length, message]`). Pick the low ones.
- `walk.py LIST OUT.jsonl` (`SECS=75 JOBS=4`): a random walk for each function in LIST. It takes steps that cost nothing
  as well as gains, because many wins need two or three rewrites of which the first changes nothing.
- `walk.py VA OUT.jsonl` (`SECS=600`): all jobs on one function; they share the best source.
- `steps.py VA OUT.jsonl`: greedy version, tries every rewrite each round.
- `reduce.py VA BASE HIT OUT`: takes out every step of a hit that isn't needed (a hit usually comes down to one or two).
- `tidy.py VA SRC`: names the helper classes, cleans up, writes `work/VA/fin.cpp` and runs a scratch match on it.
- The rewrites are automut's sets, `mutE.py` (argument and parameter classes, padded locals, sampled loads) and the
  vanishing loops of `contrib/vecgen/vanish.py`.


Typical run: score_all, a list of the low ones, walk, then reduce and tidy for each row with best 0, then read the result.
