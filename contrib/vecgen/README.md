# vecgen: growing-array functions from an element description

`python3 contrib/vecgen/elements.py 1406AE670` (run from the repo root, after `. env`) builds the array function at that
address from the element described in `elements.py`, tries the spellings that matter one axis at a time, writes the best
to `work/<VA>/candidate.cpp`, and an equal one (with its consistency notes settled) to `$READY` (default `/tmp/ready`).

- `R(va, kind, element text, comment, Ts={name: element text}, option=value ...)`; kinds: `push`, `emplace`, `reserve`,
  `resize`, `gap`. In the text `Item` is the element and `_@` becomes `_<VA>`.
- Options: `xmove` / `xdtor` range move and range destroy called from outside, `reloc` one outside call that does both and
  frees, `plain` trivially copied, `mem='cea'` the allocator at g_0000000141D0CEA0, `align`, `glob` the array is a global,
  `copy`, `app`, `params`, `ret` how an element is moved, appended, and what comes back, `mv` push by moving,
  `assign` the backward step of a gap, `els`/`elsw` an inline copy in the gap, `home` a count parameter kept in its home slot,
  `cntp` a real count parameter, `xf` a function applied to the finished text (wrappers).
- `RND` rounds, `FULL=n` then n random combinations (use it: single steps stall on plateaus), `TOP` lines printed.
- `trees.py`: `tgrp` nests the element's members into small structs in every way; `ztree`/`mtree` do it for a class with a
  vtable pointer that starts at zero. **Which nesting it is shows in the loop's base offset** (see MATCHING_LESSONS.md,
  "Growing arrays: the element's nesting").
- `ax.py VA` prints a function compactly, with the grow and free blocks folded.
