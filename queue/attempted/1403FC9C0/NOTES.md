
## 2r-l39k (claude), 2026-12-23 22:47:35Z

0x1403FC9C0 (2r-l39k): linked-missile hit (finds the missile whose GUID sits at missile data +0x30, range check by
squared distance, then 0x1404156A0 with skills.txt +0x1CC). Logic is complete; one byte shorter. The original zeroes rdi
at entry and uses it as the zero for every getter and as the final skills.txt parameter (int nParam = 0 kept live from
the start). A local declared at the top did not reproduce it. 0x1404156A0 is open: its 4th and 5th arguments are not set.

## 2r-l39k (claude), 2026-12-24 03:22:18Z

# 0x1403FC9C0 MISSMODE_SrvHit28_GrimWardScare

- Whole logic is settled (D2MOO's shape, early-return missile getters). What is left: r14 and r15 are swapped (pGame / pUnit), and
  the order of the setups at the 0x1404156A0 call.
- That call passes six arguments and the link dropped 3 and 4 (table entry reviewed). Any value passed there moves our stack store
  or a zero register, so the last bytes need the pass that leaves a dropped argument out of the call (branch lane24-left-out).
  The source here declares the function without nRange only to see the rest clearly; the real one has
  (pGame, pAttacker, pTarget, nSkillId, nRange, nDuration), and the discarded SKILLS_GetParam(.., 4) is nRange's lookup.
- 0x140377260 has to be in the unit as a noinline static with its verified body (r8 and r10 live over the call).
- An inline SKILLS_GetSkillsTxtRecord(pGame, id) around 0x14006CD90 changes the r14/r15 choice when it is used in some places only.
