
## 2r-cl07 (claude), 2026-12-22 08:24:13Z

# 0x140F7EE30
Reads arg->+0x14 into a local, gets the "ValueType" reflection id from a thread-safe static (0x140F7D770 with a
{text, 9} view), calls 0x1407F65C0(obj, obj->vfunc5()->table[id], &local) and finishes with 0x1407EC940(obj).
candidate.cpp gives every byte except the end: the original tail-calls 0x1407EC940 although the local's address was
passed to 0x1407F65C0. A plain unit keeps call+ret (172 vs 171 bytes after the PGO layout). Tried a block scope, a
const-reference temporary and moving the local after the static: all worse. Most likely LTCG knew 0x1407F65C0 (open)
keeps no pointer to the local; once it is matched, define it static noinline in the unit and retry.
