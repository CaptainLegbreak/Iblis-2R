struct sub_00000001403EAC80_Unit
{
    int dwUnitType;                         // 0x00
    char pad0x04[0xD4];
    void* pUnkD8;                           // 0xD8
};

struct TableEntry_1403EACC0
{
    int nValue;                             // 0x00
    char pad0x04[0x0C];
};

struct Event_1403EACC0
{
    void* pGame;                            // 0x00
    sub_00000001403EAC80_Unit* pUnit;       // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int nKind;                              // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    void (*pfnCallback)(void* pGame, sub_00000001403EAC80_Unit* pUnit);   // 0x28
};

struct Context_1403EACC0
{
    char pad0x00[0x08];
    void* pGame;                            // 0x08
    sub_00000001403EAC80_Unit* pUnit;       // 0x10
};

struct Params_1403EACC0
{
    unsigned char nIndex;                   // 0x00
    char pad0x01[0x0B];
    int nValue;                             // 0x0C
};

extern TableEntry_1403EACC0 g_000000014164D80C[];   // 0x000000014164D80C

void sub_00000001403EAC80(void* pGame, sub_00000001403EAC80_Unit* pUnit);   // 0x00000001403EAC80
void sub_00000001403AEF40(Event_1403EACC0* pEvent);   // 0x00000001403AEF40
// 0x000000014028F7C0
void sub_000000014028F7C0(sub_00000001403EAC80_Unit* pUnit, bool bFlag);
// 0x00000001403640F0
void sub_00000001403640F0(void* pUnkD8, sub_00000001403EAC80_Unit* pUnit);

// 0x00000001403EACC0
void sub_00000001403EACC0(void* pUnused, Context_1403EACC0* pContext, Params_1403EACC0* pParams)
{
    {
    Event_1403EACC0 tEvent;
    tEvent.pGame = pContext->pGame;
    tEvent.pUnit = pContext->pUnit;
    tEvent.p10 = nullptr;
    tEvent.n18 = pParams->nValue;
    tEvent.nKind = 0xB;
    tEvent.n20 = 0;
    tEvent.n24 = g_000000014164D80C[pParams->nIndex].nValue;
    tEvent.pfnCallback = sub_00000001403EAC80;
    sub_00000001403AEF40(&tEvent);
    }

    sub_00000001403EAC80_Unit* pUnit = pContext->pUnit;
    sub_000000014028F7C0(pUnit, true);
    if (pUnit && pUnit->dwUnitType == 0)
        sub_00000001403640F0(pUnit->pUnkD8, pUnit);
}
