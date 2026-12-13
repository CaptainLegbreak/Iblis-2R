struct Unit_1403E49D0
{
    char _unk0x00[0x0C];
    int nMode;                      // 0x0C
};

typedef int (*Handler_1403E49D0)(void* pContext, Unit_1403E49D0* pUnit);

struct ModeEntry_1403E49D0
{
    char _unk0x00[0x10];
    Handler_1403E49D0 pfnHandler;   // 0x10
};

ModeEntry_1403E49D0* sub_00000001403E4600(Unit_1403E49D0* pUnit, int nMode);   // 0x00000001403E4600
int sub_00000001403E4860(void* pContext, Unit_1403E49D0* pUnit, int nMode);   // 0x00000001403E4860

// Runs the handler for the unit's current mode, or the default one when the mode has none.
// 0x00000001403E49D0
int sub_00000001403E49D0(void* pContext, Unit_1403E49D0* pUnit)
{
    int nMode = !pUnit ? 0 : pUnit->nMode;
    ModeEntry_1403E49D0* pEntry = sub_00000001403E4600(pUnit, nMode);
    if (pEntry && pEntry->pfnHandler)
        return pEntry->pfnHandler(pContext, pUnit);
    return sub_00000001403E4860(pContext, pUnit, nMode);
}
