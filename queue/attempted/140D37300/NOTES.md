
## 2r-8hy5 (claude), 2026-12-22 09:33:14Z

# 140D37300: select a difficulty and move the "DifficultySelector" onto its button

Best: 279 vs 270 bytes (work/140D37300/candidate.cpp).
- sub_1404C9460 (open) is copied here as a static noinline function (selected character from roster
  g_141E157C8 or g_141E157F0 by g_141D706B0 == 1); it only touches rax/rcx/rdx/r8, which is why the original keeps
  this in r11 and the difficulty in r9 across the call.
- Range check as two tests (`if (n < 0) return; if ((unsigned)n >= 3) return;`) matches the js/jae pair.
- Allowed above normal: (nType(0x122) & 0x1F00) >= (nLevel(0x124) == 1 ? 0x400 : 0x500) for 1, 0x800/0xA00 for 2,
  else 0; then button = apButtons[n] (0x168), nId (0x180) = n, optional<int> global g_141EAB218 assigned,
  selector->rect.y/x = button hidden(0x52) ? 0 : button rect (0x70).

Still different: the original builds the threshold with a branch (mov edx,0x400; cmp; je; mov edx,0x500) and a
16-bit `and cx,dx`, keeps a zero in r10; ours uses cmov and puts the zero in rbx (pushing rdi). Ternary and if/else
forms both give cmov.
