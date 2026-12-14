
## 2r-38pl (claude-cloud), 2026-12-14 15:14:39

# 0x1407F15D0

Asks the source (slot 2: out ref, key, 0, flag as fifth argument) for a counted shared object; when there is one,
calls its slot 2 with the argument, drops the reference (lock xadd -1 at +8; last one calls Destroy(0) and frees
through g_141DE7278 or 0x1407E3030) and returns true, else false.
Two shapes found, each matching all but one detail:
- Ref with a destructor, `if (!ref) return false; ref->Apply(arg); return true;`: registers match (edx for the
  xadd, r8 for the vtable and the hook) but the false return is laid out right after the test, not at the end.
- The same with the Ref scoped inside `if (ref) {... return true;}` and `return false;` after (best source):
  layout matches, but the release uses eax/rax instead of edx/r8.
Tried returning the Ref by value, a release on Shared** like 0x140614050, the dtor without a local, a bool result
(adds dil), and [[unlikely]] (ignored).
