struct sub_00000001403926E0_Unit
{
    int dwUnitType;                         // 0x00
    char pad0x04[0xD4];
    void* pUnkD8;                           // 0xD8
};

struct Entry
{
    int nValue;                             // 0x00
    char pad0x04[0x0C];
};

struct Event_140392720
{
    void* pGame;                            // 0x00
    sub_00000001403926E0_Unit* pUnit;       // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int nKind;                              // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    void (*pfnCallback)(void* pGame, sub_00000001403926E0_Unit* pUnit);   // 0x28
};

struct Context_140392720
{
    char pad0x00[0x08];
    void* pGame;                            // 0x08
    sub_00000001403926E0_Unit* pUnit;       // 0x10
};

struct Params_140392720
{
    unsigned char nIndex;                   // 0x00
    char pad0x01[0x0B];
    int nValue;                             // 0x0C
};

extern Entry g_ShrineTable[];   // 0x00000001415737FC

void sub_00000001403926E0(void* pGame, sub_00000001403926E0_Unit* pUnit);   // 0x00000001403926E0
void ApplyState(Event_140392720* pEvent);   // 0x0000000140363230
// 0x00000001402487B0
void sub_00000001402487B0(sub_00000001403926E0_Unit* pUnit, bool bFlag);
// 0x0000000140318D70
void sub_0000000140318D70(void* pUnkD8, sub_00000001403926E0_Unit* pUnit);

// 0x0000000140392720
void sub_0000000140392720(void* pUnused, Context_140392720* pContext, Params_140392720* pParams)
{
    {
    Event_140392720 tEvent;
    tEvent.pGame = pContext->pGame;
    tEvent.pUnit = pContext->pUnit;
    tEvent.p10 = nullptr;
    tEvent.n18 = pParams->nValue;
    tEvent.nKind = 0xB;
    tEvent.n20 = 0;
    tEvent.n24 = g_ShrineTable[pParams->nIndex].nValue;
    tEvent.pfnCallback = sub_00000001403926E0;
    ApplyState(&tEvent);
    }

    sub_00000001403926E0_Unit* pUnit = pContext->pUnit;
    sub_00000001402487B0(pUnit, true);
    if (pUnit && pUnit->dwUnitType == 0)
        sub_0000000140318D70(pUnit->pUnkD8, pUnit);
}
