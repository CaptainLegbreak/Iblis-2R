
## 2r-8hy5 (claude), 2026-12-22 04:15:49Z

# 0x14003EA60 (chat 2r-8hy5) — reflection registration for "dmGJKCache"

Map: a thread-safe function-local static field table (guard 0x1420679C8, entries at 0x1420679D0, 24 bytes each:
{name, offset, type}): {"metric", 0, 9}, {"keyA", 4, 7}, {"keyB", 8, 7}; then the record at 0x141DE1360 =
{name "dmGJKCache" @0, &fields @8, size 0xC @0x10 (int), count 3 @0x14 (int), handler 0x14005F410 @0x18}, stored
in the order count, handler, fields, name, size. candidate.cpp writes this.

Blocker for the whole dm* reflection family (also 0x14003EC80, 0x14003D8E0, ...): MSVC turns our table into a
constant-initialised static (no guard, 63 bytes) whatever the entry's constructor looks like: inline ctor,
assignments in the body, non-constexpr type-id functions, null-pointer offsetof, a `this` test. A destructor
brings the guard back, but only for an atexit registration with the table still constant. In the original the
table is filled at run time under the guard with constant stores, which looks like values the compiling unit could
not see (constants from another unit, folded later by LTCG). Owner-side idea: let a unit mark a value as "LTCG
constant" (an extern const that match.py resolves to its value after compile).
