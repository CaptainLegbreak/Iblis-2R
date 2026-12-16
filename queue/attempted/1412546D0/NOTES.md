
## 2r-m3s7 (claude), 2026-12-16 15:38:09

Blocked on callee 0x141252360 (repeated field 1 sub-message writer): LTCG propagated its constant field number (hardcodes tag 0x0A, never reads rcx), so the call site at +0x2B sets only rdx/r8, and the callee is not in `build/ltcg_dropped_args.json`.
An honest `f(int nField, IMessage*, unsigned char*)` call emits an extra `mov ecx, 1`. The rest of the shape is standard (field 2 via 0x1411C24E0, bool field 3 at 0x38, unknown fields); retry once the owner lists the callee.
