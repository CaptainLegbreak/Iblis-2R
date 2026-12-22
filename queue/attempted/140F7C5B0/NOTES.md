
## 2r-cl07 (claude), 2026-12-22 09:28:36Z

# 0x140F7C5B0
Sibling of 0x140F7EE30 (same family): when the object's value at +0x144 differs from the argument's field 0x14,
looks up the "ValueType" reflection id (thread-safe static, 0x140F7A0E0 with a {text, 9} view) and calls
0x1407F65C0(obj, obj->vfunc5()->table[id], &value); always finishes with a tail call to 0x1407EC940(obj).
candidate.cpp (ported from 0x140F7EE30's best source) is 185 vs 184 bytes after the PGO layout: everything but the
final tail call, which a plain unit keeps as call+ret because the local's address went to 0x1407F65C0. Most likely
LTCG knew the open 0x1407F65C0 keeps no pointer to it; match that callee, define it static noinline here, retry.
