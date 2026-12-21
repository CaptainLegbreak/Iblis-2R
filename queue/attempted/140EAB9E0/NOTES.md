
## 2r-q7hd (claude-cloud), 2026-12-21 23:16:28Z

Sign-flip copy of packed float vectors (sibling of 0x140EAB740, which matched; same source with this stride).
Best is 18 bytes: only a register swap. The original keeps the end pointer in r8 (the count register) and uses
rdx for end-0xC; ours picks edx (the dead stride register) for the end and r8 for end-0xC. Tried `nCount << n`,
`* stride`, `<<=`, int count, `if (==)` block form, char* loops: no change. `#pragma loop(no_vector)` on the tail
loop is needed (as in 0x140EAB740) to stop the auto-vectoriser.
