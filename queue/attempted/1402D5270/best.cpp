#include "D2Assert.h"

// A lambda that captures the unit and the game by reference: for a unit in state 186 (when the game is not the
// classic version) or for a player in neither state 186 nor state 7, it reads the form's triple from the table.

struct StatList_1402D5270
{
    char _unk0x000[0x1C];
    int nFlags;                             // 0x1C
    char _unk0x020[0xB30 - 0x20];
    unsigned int dwStateFlags[8];           // 0xB30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x88 - 0x04];
    StatList_1402D5270* pStatList;          // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
};

struct Triple_140298E50
{
    double a;
    double b;
    double c;
};

struct D2DataTablesStrc { char _unk0x000[0x2D0]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
void sub_0000000140298E50(unsigned char nVersion, unsigned int nId, void* pUnused, Triple_140298E50* pOut);   // 0x0000000140298E50

__forceinline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    const unsigned char nVersion = *(const volatile unsigned char*)&pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > nState && pUnit->pStatList && pUnit->pStatList->nFlags < 0 &&
           (pUnit->pStatList->dwStateFlags[nState >> 5] & (1u << (nState & 31)));
}

inline Triple_140298E50 GetFormTriple(D2GameStrc* pGame, D2UnitStrc* pUnit, int bFlag)
{
    Triple_140298E50 tResult;
    sub_0000000140298E50(pGame->nVersion, sub_00000001402385C0(pUnit, 4, bFlag), pGame, &tResult);
    return tResult;
}

inline bool UNITS_IsPlayer(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0;
}


struct Lambda_1402D5270
{
    D2UnitStrc** ppUnit;
    D2GameStrc** ppGame;

    Triple_140298E50 operator()() const;
};

// 0x00000001402D5270
Triple_140298E50 Lambda_1402D5270::operator()() const
{
    Triple_140298E50 tResult = {};
    D2UnitStrc* pUnit = *ppUnit;
    if (pUnit)
    {
        if (STATES_CheckState(pUnit, 186) && (*ppGame)->nVersion != 1)
        {
            sub_0000000140298E50((*ppGame)->nVersion, sub_00000001402385C0(pUnit, 4, 1), *ppGame, &tResult);
        }
        else if (UNITS_IsPlayer(pUnit) && !STATES_CheckState(pUnit, 186) && !STATES_CheckState(pUnit, 7))
        {
            sub_0000000140298E50((*ppGame)->nVersion, sub_00000001402385C0(pUnit, 4, (*ppGame)->nVersion != 1), *ppGame, &tResult);
        }
    }

    return tResult;
}
