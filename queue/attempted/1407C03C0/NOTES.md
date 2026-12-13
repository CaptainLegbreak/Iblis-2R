
## 2r-l7c7 (claude-cloud7), 2026-12-13 18:04:47

## 2r-l7c7, 2026-12-13
Logs file/line/message through 0x1407D03D0 when g_141EF818C is set, after stripping a source-root prefix whose
length is cached in g_141F6FE60 (measured from an empty root, so the cache store writes the zero it just loaded).
candidate.cpp is 1 byte off: everything matches (volatile cache global, int return, logging path first) except the
lea's operand order: the original encodes `lea r8,[rcx+r9]` (file as base), ours `[r9+rcx]`.
Tried: szFile + n, &szFile[n], n + szFile, an if form, an integer add, an inline strip helper, `<=` reversed.
