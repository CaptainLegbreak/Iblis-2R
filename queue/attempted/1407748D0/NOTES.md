
## 2r-l34k (claude), 2026-12-30 10:04:33Z

1214 of 1214 bytes, same instructions, three spots left:
- third memcpy after a longer replacement: the original adds and subtracts nWith after i (`pLonger + i, + nWith`; `- nWith - i`), ours before it. The
  compiler sorts a sum by when each variable was created, so nWith should be a younger variable than i and pLonger; none of the
  shapes tried (parameters of an inline helper, references, one-member structs, a second copy, re-reading tWith.nLength) did it.
- third loop: `i = 0` stands between `sub ebp, r13d` and `inc ebp` in the original, after the loop test in ours.
What got it here: C++17, a move constructor and a move assignment that swaps and then clears its argument, `unsigned& nOut` and `int& i` (a counter
used through a reference keeps `add` and `inc` apart in the two branches), no variable for the longer length.
