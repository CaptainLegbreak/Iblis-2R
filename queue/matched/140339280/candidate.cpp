struct Game;
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
typedef int (*ModeFn_140339280)(Game* pGame, Unit* pUnit, int nArg1, int nArg2);
extern ModeFn_140339280 g_00000001415723D0[];   // 0x00000001415723D0
void sub_0000000140338F70(Game* pGame, Unit* pUnit, int nArg1, int nArg2, int nArg3);   // 0x0000000140338F70

// Runs the unit's mode handler; when it returns 2 and the mode stayed the same or moved to a nonzero mode, carries on
// with 0x140338F70.
// 0x0000000140339280
void sub_0000000140339280(Game* pGame, Unit* pUnit, int nArg1, int nArg2, int nArg3)
{
    int nMode = 0;
    if (pUnit)
        nMode = pUnit->mode;
    if (!g_00000001415723D0[(unsigned int)nMode])
        return;
    ModeFn_140339280 pfnMode = g_00000001415723D0[nMode];
    if (pfnMode(pGame, pUnit, nArg1, nArg2) != 2)
        return;
    int nNewMode = 0;
    if (pUnit)
        nNewMode = pUnit->mode;
    if (nMode != nNewMode && !nNewMode)
        return;
    sub_0000000140338F70(pGame, pUnit, nArg1, nArg2, nArg3);
}
