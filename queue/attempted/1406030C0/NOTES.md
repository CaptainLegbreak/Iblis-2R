
## 2r-cl07 (claude), 2026-12-21 05:25:17Z

# 0x1406030C0 notes (2r-cl07)

Reserve for a growable array of 24-byte elements (four ints and a pointer) whose capacity word keeps a
"storage not owned" flag in its top bit. Same routine as the matched 1404C4370 (40-byte elements), which was
matched from 1402DF0D0.

candidate.cpp has the right size (273): the element needs a member-wise operator= to get the original's
per-field copies. Left: the copy loop's registers (the original walks the source in r8 and the output in rdx;
ours uses rcx and r8). Tried: post-increment output, loads in other orders, a while loop, a copy constructor with
placement new, pairs of ints with their own operator=, and a void operator=.
