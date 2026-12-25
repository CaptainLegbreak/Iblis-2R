#include "D2Assert.h"
typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x00[0x298];
    int nFlagCount;                         // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

struct Record_14045A780
{
    char pad000[0x1C];
    int n1C;                                // 0x1C
    char pad020[0xAF0 - 0x20];
    unsigned int dwFlags;                   // 0xAF0
};
struct Unit
{
    int type;                             // 0x000
    char pad004[0x88 - 0x04];
    Record_14045A780* stats;                // 0x088
    char pad090[0x1BD - 0x90];
    uint8_t tableIndex;                     // 0x1BD
};
inline bool IsType_14045A780(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        return true;
    }
    return false;
}
struct D2GameStrc;
struct D2UnitStrc;
struct D2AiControlStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void sub_00000001403F5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState);   // 0x00000001403F5EB0
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct AiTick_14045A780
{
    int* pAiControl;                        // 0x00
};

// Clears state 0xC when it is set, goes back to the AI's own state and thinks again on the next frame.
// 0x000000014045A780
void sub_000000014045A780(D2GameStrc* pGame, D2UnitStrc* pUnitArg, AiTick_14045A780* pTick)
{
    int* pAiControl = pTick->pAiControl;
    Unit* pUnit = reinterpret_cast<Unit*>(pUnitArg);
    if (pUnit && IsType_14045A780(pUnit))
    {
        uint8_t nVersion = pUnit->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (g_aDataTables[nVersion].pDataTables->nFlagCount > 0xC)
        {
            Record_14045A780* pRecord = pUnit->stats;
            if (pRecord && pRecord->n1C < 0 && (pRecord->dwFlags & 0x1000))
                sub_00000001402554A0(pUnitArg, 0xC, 0);
        }
    }
    sub_00000001403F5EB0(pGame, pUnitArg, reinterpret_cast<D2AiControlStrc*>(pTick->pAiControl), *pAiControl);
    sub_00000001403D47E0(pGame, pUnitArg, 1);
}
