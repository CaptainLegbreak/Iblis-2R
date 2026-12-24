#include "D2Assert.h"
// Sets a unit's state value with 0x1402554A0; for unit types 0, 1 and 3 whose version's data table has an entry
// count above 0x55, also sets state 0x55 when the unit's record at +0x88 is negative at 0x1C and has flag 0x200000.
// Then refreshes its skill states (0x140369C10) and finishes with 0x1403610A0.
typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x00[0x298];
    int nFlagCount;                         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

struct Record_140432770
{
    char pad000[0x1C];
    int n1C;                                // 0x1C
    char pad020[0xAF8 - 0x20];
    unsigned int dwFlags;                   // 0xB38
};
struct Unit
{
    int type;                             // 0x000
    char pad004[0x88 - 0x04];
    Record_140432770* stats;                // 0x088
    char pad090[0x1BD - 0x90];
    uint8_t tableIndex;                     // 0x1BD
};
inline bool IsType_140432770(Unit* pUnit)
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
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void sub_0000000140369C10(Unit* unit);   // 0x0000000140369C10
void SKILLS_ClampVitalsAndUpdateAnimRate(Unit* pUnit);   // 0x00000001403610A0

// 0x0000000140432770
void sub_0000000140432770(D2GameStrc* pGame, Unit* pUnit, int nValue)
{
    sub_00000001402554A0((D2UnitStrc*)pUnit, nValue, 0);
    if (pUnit && IsType_140432770(pUnit))
    {
        uint8_t nVersion = pUnit->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (g_aDataTables[nVersion].pDataTables->nFlagCount > 0x55)
        {
            Record_140432770* pRecord = pUnit->stats;
            if (pRecord && pRecord->n1C < 0 && (pRecord->dwFlags & 0x200000))
                sub_00000001402554A0((D2UnitStrc*)pUnit, 0x55, 0);
        }
    }
    sub_0000000140369C10(pUnit);
    SKILLS_ClampVitalsAndUpdateAnimRate(pUnit);
}
