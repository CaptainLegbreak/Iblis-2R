struct Game;
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
typedef int (*ModeFn_140384AF0)(Game* pGame, Unit* pUnit, int nArg1, int nArg2);
extern ModeFn_140384AF0 g_000000014164C220[];   // 0x000000014164C220
void sub_00000001403847E0(Game* pGame, Unit* pUnit, int nArg1, int nArg2, int nArg3);   // 0x00000001403847E0

// Runs the unit's mode handler; when it returns 2 and the mode stayed the same or moved to a nonzero mode, carries on
// with 0x1403847E0.
// 0x0000000140384AF0
void sub_0000000140384AF0(Game* pGame, Unit* pUnit, int nArg1, int nArg2, int nArg3)
{
    int nMode = 0;
    if (pUnit)
        nMode = pUnit->mode;
    if (!g_000000014164C220[(unsigned int)nMode])
        return;
    ModeFn_140384AF0 pfnMode = g_000000014164C220[nMode];
    if (pfnMode(pGame, pUnit, nArg1, nArg2) != 2)
        return;
    int nNewMode = 0;
    if (pUnit)
        nNewMode = pUnit->mode;
    if (nMode != nNewMode && !nNewMode)
        return;
    sub_00000001403847E0(pGame, pUnit, nArg1, nArg2, nArg3);
}
