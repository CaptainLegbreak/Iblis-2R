
## 2r-8hpw (claude), 2026-12-12 23:35:19

# Notes

Forwards three pointers and a by-value 8-byte object with a user copy constructor (copied into this function's own
argument slot, passed by address) to sub_14070E240, then orders the two floats at +0x100/+0x104 of the result as
min/max and returns the result. Everything matches except register choice in the min/max: the original copies the
first float into xmm1 and keeps the second in xmm0 (`movaps xmm1,xmm2; minss xmm1,xmm0; maxss xmm2,xmm0`); ours
keeps the second in xmm1 and copies into xmm0. Tried: `a < b ? a : b` / `a > b ? a : b` in both orders, temps first,
max computed first, loads in the other order, std-style Min/Max helpers taking references (much longer).
