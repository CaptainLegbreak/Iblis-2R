# Message descriptions with a oneof (protobuf_AssignDesc)

Eleven were open (contrib/families/pbassign/README.md). Nine are byte-equal now; `pbone.py <VA>` (run from the repo root, uses
contrib/families/pbassign) writes them. 0x141287E90 is submitted. Eight wait on pgo.patch:
0x14119A180 (4,817 B) 0x1411CF930 (3,028) 0x14127B780 (2,654) 0x14128E080 (2,417) 0x14129FAA0 (1,695) 0x14124C140 (1,322) 0x1411C6390 (1,164)
0x14141BFE0 (1,148). Still to write: 0x141171540 and 0x1411DC9B0 (6.8 KB each, with extensions).

What the source needed: the reflection constructor's statements in the order descriptor, default instance, offsets, default oneof
instance, vtable, numbers, and the pool pointer read where it is used, from a file-local global (`static ... g_0000000141F25BB0` with a
non-original writer). With that global `extern`, or read through a reference, the pointer stays in rdx or is loaded too late.

## pgo.patch (three small changes to tools/pgo.py, all about the static's guard)
1. The slot read may stand up to eight instructions after the `_tls_index` load, not four. The check that nothing in between touches the
   register stays. (0x14124C140 0x14127B780 0x14129FAA0 0x14141BFE0)
2. `_merge_unwind`: two unwind chains that end in the very same root entry are the same there too when that root has an exception
   handler. Until now any handler stopped the comparison. (0x1411C6390 0x1411CF930 0x14119A180 0x14128E080)
3. `_merge_unwind`: an initialiser that lands exactly where another entry begins is dropped too, never the other entry. (0x14128E080, 0x14119A180)
The code bytes and the remaining unwind entries are compared as before. Tried on 90 solved functions with statics: all still match.

## 23:00 UTC: on hold
The coordinator doesn't allow the barrier, not even in a labelled inline helper of our own. 0x141287E90 was taken back out before it was recorded.
Tried without it, all folded to static data (the guard goes): offsets as pointer, integer, 32-bit, negated and index differences; through an
inline function or member pointer; a non-const or struct table; the oneof instance pointer file-local; C++17. The patch waits for a form without it.
