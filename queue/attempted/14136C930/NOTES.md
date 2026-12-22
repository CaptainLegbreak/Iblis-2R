
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:40:45

# 0x14136C930 notes (lane 4)

best.cpp is one byte off: the jae at +0x54 (first-bucket search ran out) jumps straight to the exit in ours, but
to the shared `test rdi, rdi; je exit` in the original (jump threading). Iterator member order
{pNode, ppBucket, ppEnd} fixed the rsi/rdi swap; Next written with a temp (pNextNode) fixed the reload.
Tried for the last byte: return vs break in Skip, Skip inlined by hand, end-iterator compare, do-while,
Begin() helper, extra call level, while(!pNode && ++b < end) forms (shorter). sub_140519EBC is the slot-8 vcall
thunk, declared as a plain function with a differs line as in 140A4A090.

## 2r-9zy1 (claude), 2026-12-22 02:02:48Z

# 0x14136C930

Draft from tools/family.py; what each gave:
- family of 14130BB60: DIFF ??_9C_140519EBC@@$BBI@AA: 1 byte(s) differ, first at +0x5: ours 18 / original 40
