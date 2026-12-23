0x1401249A0 (client MISSILE_ScanAreaCreateMissiles, takes (pMissile, pTarget): the unused second parameter fixes the home-slot spills).
Everything is byte-equal except the opening `pMissile ? nDataSet : 0` / `pMissile ? dwClassId : -1`: the original puts the null case
first (`jne`) with `mov edx, -1`. `!pMissile ? ... : ...` (or if/else with the null case first) gets the layout but MSVC then writes
`lea edx, [rcx - 1]` (rcx is known 0). The plain ternaries keep `mov edx,-1` but put the non-null case first. Getters as early returns
(`if (!pUnit || type != 3) return 0; p = data; if (!p) return 0;`) were needed for the jump threading; struct field order of the
callback argument: owner, origin, castId first.
