
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:53:35Z

# 0x14003DCC0 — reflection registration of dmContact::Edge (and siblings 0x14003E240 dmCapsule, 0x14003EC80 dmConvexContact)

Logic in candidate.cpp: a function-local static table of {name, offset, size} fields, built under the thread-safe
static guard, then the type record at 0x141DE1320 gets its field count, create function (0x14005F410), table,
name and size. Blocker: the original builds the table at run time under `_Init_thread_header` (its field
constructor was inlined only after the front end chose dynamic init, as LTCG does across units); our compiler
sees an inline constructor with constant arguments and puts the table in static data, leaving a 63-byte function.
Tried a non-const table and null-pointer member offsets (not a constant expression); both still fold.
