SrvHit-style pattern spawn (sibling of verified 0x1403A5E50): HitSubMissile in a spreading pattern through 0x140368C90,
count = HitPar1 + (level-1)*HitPar2, else the skill's calc (SkillsTxt +0x19C) clamped to 1, initializer 6.
Best source is instruction-for-instruction equal except one thing: the original reloads pMissile->pMissileData
([rbx+0x10]) before each getter (skill, level, the level for the count) and tests it each time; ours loads it once.
Tried: memset vs `= {}`, a union for the data pointer, writing through a D2MissileStrc*, __forceinline getters,
`&&` getters (they reload but break the frame), and all 210 orders of the parameter stores: no reload in any.
Note: in 0x14039A1C0 the same getters DO reload when the skill/level stores follow memset+flags+owner directly;
here the X/Y switches sit between and the load is kept. The cause is still open (LTCG-inlined getters?).
ClassId must be `unsigned` returning 0xFFFFFFFF (else `lea edx,[rbx-1]`).
