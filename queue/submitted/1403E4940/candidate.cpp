struct Unit_1403E49D0
{
    char _unk0x00[0x0C];
    int nMode;                      // 0x0C
};

typedef void (*Start_1403E4940)(void* pContext, Unit_1403E49D0* pUnit, int nArgA, int nArgB);

struct ModeEntry_1403E49D0
{
    char _unk0x00[0x08];
    Start_1403E4940 pfnStart;       // 0x08
};

ModeEntry_1403E49D0* sub_00000001403E4600(Unit_1403E49D0* pUnit, int nMode);   // 0x00000001403E4600
int sub_00000001403E4860(void* pContext, Unit_1403E49D0* pUnit, int nMode);   // 0x00000001403E4860

// Runs the start handler for the unit's current mode, or the default one when the mode has none.
// 0x00000001403E4940
void sub_00000001403E4940(void* pContext, Unit_1403E49D0* pUnit, int nArgA, int nArgB)
{
    int nMode = !pUnit ? 0 : pUnit->nMode;
    ModeEntry_1403E49D0* pEntry = sub_00000001403E4600(pUnit, nMode);
    if (pEntry)
    {
        Start_1403E4940 pfnStart = pEntry->pfnStart;
        if (pfnStart)
        {
            pfnStart(pContext, pUnit, nArgA, nArgB);
            return;
        }
    }
    sub_00000001403E4860(pContext, pUnit, nMode);
}
