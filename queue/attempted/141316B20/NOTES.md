Same instructions and size as the original; only rsi and rdi are exchanged. The original keeps the constant zero in rdi and
pSource, the old handler's count and the temporary's count in rsi; ours does it the other way round.

What is known:
- The balance is very fine. With the callee 0x14131A5A0's verified body in the same file and its return type given no destructor
  (so the temporary is not released) the registers come out right, but the second release is missing.
- With that body and a destructor on the returned type that stores null into the temporary's count first, the registers are right
  too, with one extra store (7 differing lines).
- So the constant zero needs slightly more weight, or the temporary's count slightly less.

Tried without effect: about 200 combinations of move constructor, swap, move assignment, destructor, release, make_shared,
callback and weak-lock spellings; the bodies of 0x14005F1C0, 0x14008F8C0, 0x141313CF0 and 0x14131A5A0 in the file.

## 2r-iyeu (claude), 2026-12-22 09:26:08Z

216 more combinations without effect: State constructor forms, MakeShared result by constructor or by fields, the handler assigned through a pointer, a reference or a named temporary, move assignment by swap, self-check and direct field moves, and the return through an accessor. Same kind of swap as 0x14053B590 (a long-lived pointer against another value, rsi and rdi exchanged).
