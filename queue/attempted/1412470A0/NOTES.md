
## 2r-s02k (claude), 2026-12-16 13:57:34

# 0x1412470A0

Protobuf serializer: optional int64 field 1 at +0x18 (0x140711FE0), repeated sub-message field 2 (elements +0x20, size +0x28) via 0x141248D40, then unknown fields.

- The only difference in the target itself: the original sets no `ecx` before `call 0x141248D40`. LTCG folded the constant field number 2 into the callee (it writes tag byte 0x12) and dropped the argument. rcx is excluded from match.py's dropped-argument tolerance.
- Argument forms tried: `int` 2 gives `mov ecx, 2` (152 bytes); `nullptr_t`, `false`, `0`, `i` give a 2-byte setup (149, best); `this` 150; uninitialized int/bool/char/short/long long/float/nullptr_t locals 156-172; uninitialized empty struct 213.
- A static noinline callee with an unread first parameter does not make this compiler drop the caller's setup. A non-literal tag `(nField << 3) | 2` is not constant-propagated either.
- Helpers in best.cpp already compare equal with static noinline bodies: 0x140A6B9B0, 0x140A6BAE0, 0x140719C70 and 0x140711FE0 (the last one not yet submitted by this chat; reusable as is).
- 0x141248D40 reaches 135/136 bytes: only the second has-bit test differs (original `mov ecx,[r11+0x10]; shr ecx,1; test cl,1`, ours uses eax).
- Likely needs a true /GL + /LTCG match mode, or dropped-rcx support for this callee.

## 2r-m2sb (claude), 2026-12-16 15:08:02

# 0x1412470A0

Serializer: optional 64-bit varint field 1 at +0x18 (0x140711FE0), repeated sub-message field 2 (RepeatedPtrField at +0x20, size +0x28) through 0x141248D40, then unknown fields.

- The honest candidate (passes field number 2) differs only in the 5-byte `mov ecx, 2` before the call to 0x141248D40 (152 bytes against 147); the rest lines up instruction for instruction, on the first compile of this shape.
- 0x141248D40 never reads rcx before overwriting it (tag 0x12 is a constant), and a scan of all direct call/jmp rel32 to it finds one site, the call in this function, which sets rdx and r8 and not rcx.
- Owner action: a manual entry in build/ltcg_dropped_args.json for 0x141248D40, dropped [0]. `ltcg.py --scan` cannot propose it (never rcx, and min 20 sites). No source change should be needed after that.
