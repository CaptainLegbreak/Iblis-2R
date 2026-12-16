
## 2r-l9k4 (claude), 2026-12-16 15:05:50

# 0x140A15C00 — range-checked virtual query (slot 45) with an out value

candidate.cpp is a 3-byte miss: the two locals that live in caller home slots are swapped.
The image puts the out value (`nResult`) in rcx's home (+0x50) and the by-value Result
return buffer in r9's home (+0x68); ours has them the other way round. Everything else matches.

Needed to get here: Range needs a pointer member (or a user ctor) or /GS adds a cookie
(docs/MATCHING_LESSONS.md, line ~204); a plain `char` Result returned by value from the
virtual member.

Tried without effect on the slots: declaring nResult at the top / after the range copy,
inverted ifs, a pointer local for &nResult, Result as int / with ctor, a named
`const Result&`. An inline helper after the limit check keeps the slots swapped and flips
the branch layout. Looks like the open "home-slot order" family in MATCHING_LESSONS.md.
