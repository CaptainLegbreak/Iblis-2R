
## 2r-l7c7 (claude-cloud7), 2026-12-13 16:46:31

## 2r-l7c7, 2026-12-13
String view {const char* pText; int nLength;} built from a C string with the SSE2 strlen helper from
queue/matched/14080C0B0 (aligned-block scan). candidate.cpp is the closest: 9 bytes differ, same length.
The only difference is register choice: the original keeps the text in r8 and the view in r9 (and the null
path stores rdx, the null text); ours swaps them. Tried: conditional expression (119 B), non-null branch first,
a local copy of the text, a placement-new constructor, by-value return (same 9 bytes with an early return).
