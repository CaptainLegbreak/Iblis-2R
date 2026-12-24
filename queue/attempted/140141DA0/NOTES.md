
## 2r-c104 (claude), 2026-12-24 00:56:37Z

# 0x140141DA0 UNITSND_UpdateFootsteps (Iblis-Codex 0x004CAF60)

The whole function is there; 13 instructions differ, in two places. Shapes that got it this far:

- SKILLDESC_GetCyclicDistance is inlined three times; `nStepLength & (nStepLength - 1)` must be written out each time, not through an nMask
  local (that alone moves `nOffset & mask` in front of the first test, as in the original). MINIMUM is a macro, not a function.
- The previous frame comes from the unit (+0x60), the next one is `nFrame + (int)((float)nSpeed * pSettings->fRate)`.
- The monster's base id has its own inlined body with 0x140293F90 (dropped fifth argument) and one exit.

Left: (1) at +0x1C7 the original keeps the settings pointer in rcx and nSteps * nSpeed in r8d, and copies the tick (`mov r10d,[rcx+14h];
mov [rsp+38h],r10d; mov r8d,r10d; sub r8d,[rbx+0D0h]`); ours has r11, ecx and r8d. (2) At +0x317 the original loads the previous frame
[rbx+60h] in both arms of the third distance; ours loads it once before the test.
Tried: tick/period/elapsed in every order, the tick read twice, settings through a local or a getter, references, signed and unsigned
fields, the third call through a function of its own reading the unit, two walks of 290 s.
