#include "D2Assert.h"

// A lambda over a unit and the game: whether the unit's form has a usable rectangle for an equipment slot (1 to
// 12; players have 12 slots, others 10, and in the classic version only players have them, 10 slots).

struct StatList_14031F750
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
    StatList_14031F750* pStatList;          // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
};

struct Rect_14031F750
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct FormRecord_14031F750
{
    char data[0xF0];
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char _unk0x02D4[0x15A8 - 0x2D4];
    FormRecord_14031F750* pForms;           // 0x15A8
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560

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
    const unsigned char nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > nState && pUnit->pStatList && pUnit->pStatList->nFlags < 0 &&
           (pUnit->pStatList->dwStateFlags[nState >> 5] & (1u << (nState & 31)));
}

inline int UNITS_GetType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

struct Lambda_14031F750
{
    D2UnitStrc* pUnit;
    void* pUnused;
    D2GameStrc* pGame;

    bool operator()(int nSlot) const;
};

// 0x000000014031F750
bool Lambda_14031F750::operator()(int nSlot) const
{
    if (pUnit && STATES_CheckState(pUnit, 186))
    {
        return false;
    }

    int nSlots = UNITS_GetType(pUnit) == 0 ? 13 : 11;
    if (pGame->nVersion == 1)
    {
        nSlots = UNITS_GetType(pUnit) == 0 ? 11 : 0;
    }

    if (nSlot <= 0 || nSlot >= nSlots)
    {
        return false;
    }

    int nForm = 11;
    if (pUnit && pUnit->dwUnitType == 0)
    {
        nForm = sub_000000014027F560(pUnit, 0, pGame->nVersion != 1);
    }

    int nOffset;
    switch (nSlot)
    {
    case 1:
        nOffset = 0x64;
        break;
    case 2:
        nOffset = 0x78;
        break;
    case 3:
        nOffset = 0x3C;
        break;
    case 5:
    case 12:
        nOffset = 0x50;
        break;
    case 6:
        nOffset = 0x8C;
        break;
    case 7:
        nOffset = 0xA0;
        break;
    case 8:
        nOffset = 0xB4;
        break;
    case 9:
        nOffset = 0xC8;
        break;
    case 10:
        nOffset = 0xDC;
        break;
    default:
        nOffset = 0x28;
        break;
    }

    D2_ASSERT(pUnit && pUnit->nVersion >= 1 && pUnit->nVersion <= 3);
    const Rect_14031F750 tRect = *(const Rect_14031F750*)(g_aDataTables[pUnit->nVersion].pDataTables->pForms[nForm].data + nOffset);
    if (tRect.nBottom < 0 && tRect.nLeft < 0 && tRect.nRight < 0 && tRect.nTop < 0)
    {
        return false;
    }
    return true;
}
