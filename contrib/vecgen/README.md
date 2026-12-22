# vecgen: growing-array functions from an element description

`python3 contrib/vecgen/elements.py 1406AE670` (run from the repo root, after `. env`) builds the array function at that
address from the element described in `elements.py`, tries the spellings that matter one axis at a time, writes the best
to `work/<VA>/candidate.cpp`, and an equal one (with its consistency notes settled) to `$READY` (default `/tmp/ready`).

- `R(va, kind, element text, comment, Ts={name: element text}, option=value ...)`; kinds: `push`, `emplace`, `reserve`,
  `resize`, `gap`, `place` (find or add in a sorted table), `insert` (the same, saying whether it is new). In the text `Item` is the element and `_@` becomes `_<VA>`.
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
- `ownf(code, pre)` as `xf` makes the member inline and puts a function of its own after the class: most larger functions with a
  push built in are one `R` with a few lines of code this way (0x1403334A0, 0x1408FE020, 0x140536F30).
- `amx.py VA SECS [FROM.cpp]` runs `contrib/automut.py` again and again from the best source so far; it finishes most of the ones
  that are a few bytes off. `merge.py` puts a solved gap opener's body into the function that calls it.

## Trying variants of one candidate

`vars.py VA VARFILE` compiles every variant a varfile defines (`V = {name: [(old, new), ...]}`, replacements in
`work/<VA>/candidate.cpp`), four at a time, best first, without touching the candidate. Varfiles here:
`capword.py` (the growth sums read a local copy of the capacity word), `capstore.py` (that, times the ways to store the
new capacity), `capsource.py` (where the sums and the xor read the word). `grow.py` holds the growth forms as
replacements. `orders.sh VA` lists the operand orders each variant gave; `pat.py REGEX` finds solved functions whose
original has an instruction pattern.

`vanish.py` is a varfile too: it puts a loop that vanishes at every statement position of the inline code and the target, four kinds
at each (`python contrib/vecgen/vars.py <VA> contrib/vecgen/vanish.py`, about 150 compiles; `KINDS=a` tries one kind only). Run it on
any function that is right except for the order of operands or a register pair; see "A loop that vanishes" in docs/MATCHING_LESSONS.md.
