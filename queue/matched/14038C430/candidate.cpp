struct Unit_14038C430
{
    char _unk0x00[0x0C];
    int nMode;                      // 0x0C
};

typedef int (*Handler_14038C430)(void* pContext, Unit_14038C430* pUnit);

struct ModeEntry_14038C430
{
    char _unk0x00[0x10];
    Handler_14038C430 pfnHandler;   // 0x10
};

ModeEntry_14038C430* sub_000000014038C060(Unit_14038C430* pUnit, int nMode);   // 0x000000014038C060
int sub_000000014038C2C0(void* pContext, Unit_14038C430* pUnit, int nMode);   // 0x000000014038C2C0

// Runs the handler for the unit's current mode, or the default one when the mode has none.
// 0x000000014038C430
int sub_000000014038C430(void* pContext, Unit_14038C430* pUnit)
{
    int nMode = !pUnit ? 0 : pUnit->nMode;
    ModeEntry_14038C430* pEntry = sub_000000014038C060(pUnit, nMode);
    if (pEntry && pEntry->pfnHandler)
        return pEntry->pfnHandler(pContext, pUnit);
    return sub_000000014038C2C0(pContext, pUnit, nMode);
}
