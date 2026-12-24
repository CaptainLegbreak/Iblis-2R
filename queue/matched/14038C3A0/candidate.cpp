struct Unit_14038C430
{
    char _unk0x00[0x0C];
    int nMode;                      // 0x0C
};

typedef void (*Start_14038C3A0)(void* pContext, Unit_14038C430* pUnit, int nArgA, int nArgB);

struct ModeEntry_14038C430
{
    char _unk0x00[0x08];
    Start_14038C3A0 pfnStart;       // 0x08
};

ModeEntry_14038C430* sub_000000014038C060(Unit_14038C430* pUnit, int nMode);   // 0x000000014038C060
int sub_000000014038C2C0(void* pContext, Unit_14038C430* pUnit, int nMode);   // 0x000000014038C2C0

// Runs the start handler for the unit's current mode, or the default one when the mode has none.
// 0x000000014038C3A0
void sub_000000014038C3A0(void* pContext, Unit_14038C430* pUnit, int nArgA, int nArgB)
{
    int nMode = !pUnit ? 0 : pUnit->nMode;
    ModeEntry_14038C430* pEntry = sub_000000014038C060(pUnit, nMode);
    if (pEntry)
    {
        Start_14038C3A0 pfnStart = pEntry->pfnStart;
        if (pfnStart)
        {
            pfnStart(pContext, pUnit, nArgA, nArgB);
            return;
        }
    }
    sub_000000014038C2C0(pContext, pUnit, nMode);
}
