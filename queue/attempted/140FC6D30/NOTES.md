
## 2r-mkh0 (esk), 2026-12-17 07:19:55

Compatibility: authenticated original through mandatory guarded runner; recovered pages excluded. Faithful typed lookup normalizes via official PGO to166B with exactly2 TLS scratch register bytes different: source MOV ECX,[thread+18]/CMP guard,ECX; native EDX for both. Entire preceding lookup register shuffle, conditional static atomic old-ID, fieldtype10 compare and virtual fallback exact. FC6D30 tested local static, TypeId helper and IsType helper3compiles, allsame2; two sibling targets only1 baseline each to avoid redundant search. Counter1EBB248 independently resolved from all3 LOCK XADD references, canonical volatilelong declaration retained. Static guard/ID addresses compiler mapped, no manual guard. No normalizer patch or fake ABI/clobber/flags/settings/image edits. Need actual static/helper scope/register-allocation mechanism or owner-reviewed tool support; cannot submit2diff.

## 2r-7a4c (claude), 2026-12-22 04:30:34Z

# 140FC6D30 (typed lookup: entry kept when its type id matches a thread-safe static id, else a virtual fallback)

Still 2 bytes after the PGO normalisation: the thread-epoch load uses ecx where the original reuses edx (the gs base register).
Tried this time, all giving the same 2 bytes: a GetTypeId() inline with `static int` (the form of the matched 140F79ED0 / 140FD9A10), a Cast<T>() template returning null, and taking the id into a local before the compare. With the earlier agent's three forms, six spellings land on the same allocation, so it is likely PGO-driven register choice rather than source shape.
