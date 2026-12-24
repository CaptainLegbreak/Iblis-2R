
## 2r-l38k (claude), 2026-12-24 07:32:22Z

# 0x1403EAD50 OBJECTS_OperateFunction02_Shrine (D2R form of Codex 1.14d 0x00583C70), 989 B

candidate.cpp is right block for block; what is left is one register pair: the image keeps the shrine record in rsi and
the new hover text in r14 (ours the other way round, so 983 vs 989 bytes, and the saves of rsi/r14 trade places).
climb.py only fixes it by moving SetUnitFlagMask after the 6-frame event, which is the wrong order. References and
__forceinline on the hover helpers didn't change it.
D2R facts it uses (checked against the disassembly):
- pOp: game +0, object +8, player +0x10, object id +0x20; game version +0x106, frame +0x170.
- Order: assert object; mode != 0 -> 0; object data (assert type 2); assert operator GUID +0x18 == -1, then set it
  (player's +8 or -1; a one-member struct for that value gives the image's early `mov eax,-1`); anim mode 1; objects
  txt end-anim event (type 1); free the old hover (+0xF8) through the 0x141D0B100 allocator; shrine record =
  0x140280E20(object); text = 0x140BCA410(buf, 20, record +0x14), terminated at the returned length when < 20;
  hover = 0x118-byte block (display 8*len+125, expire +frame, text +0x18 copied with a strnlen/min 0xFF copy, lang
  byte +8 from 0x1404C3EA0), set even when null; refresh; flags +0x124 |= 0x100; event 6 at frame+300; shrine table
  0x14164D800 (16-byte entries, 0x18 of them) or 0x1403E86F0; reset event 5 at frame+1+1200*record+0x10; assert mode 1.
- The two hover-time stores need __iso_volatile_store32, or MSVC shrinks the memset to skip them.
