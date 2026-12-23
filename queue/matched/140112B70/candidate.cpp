#include "D2Assert.h"

// GFXUTIL_GetWeaponClassToken (1.14d 0x004DAD80 in Source/D2Client/ENGINE/GfxUtil.cpp, body from Iblis-Codex), D2R form:
// the token of the weapon drawn for one composit component: a crossbow's bolts come from the left-hand item's code,
// a bow draws nothing at the left hand, and the holy shield state draws its own shield.

struct D2AnimSeqStrc;
struct D2StatListStrc
{
    char p000[0x1C];
    int nFlags;                             // 0x01C
    char p020[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char p010[0x30];
    D2AnimSeqStrc* pAnimSeq;                // 0x040
    char p048[0x10];
    int n58;                                // 0x058
    char p05C[0x2C];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x58];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char p0F0[0x38];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2ItemsTxt
{
    char p000[0x80];
    unsigned int dwCode;                    // 0x080
    char p084[0xC];
    unsigned int dwAltCode2;                // 0x090
    char p094[0x90];
    unsigned char nComponent;               // 0x124
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct BodySlots_140112B70
{
    D2UnitStrc* apItems[13];                // 0x00
};
struct Grid_140112B70
{
    char p00[0x18];
    BodySlots_140112B70* pSlots;            // 0x18
};
struct Inventory_140112B70
{
    unsigned int dwSignature;               // 0x00
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Info;
struct Unit2D69D0;
struct Unit;

int sub_000000014029D900(D2UnitStrc* pUnit, int nStateMask);   // 0x000000014029D900
// iblis: differs the same object under the type name this unit uses; the caller tests the result as a flag
D2UnitStrc* sub_000000014006E4F0(int nUnitId, int nUnitType);   // 0x000000014006E4F0
// iblis: differs this caller uses the unit it returns (rax is tested and passed on)
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Inventory_140112B70* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same objects under the type names this unit uses
void sub_0000000140293F90(Unit2D69D0*, int*, int*, int*);   // 0x0000000140293F90
int sub_00000001402D6AE0(Unit*, unsigned int, unsigned int, int, void*, int*, unsigned char);   // 0x00000001402D6AE0
// iblis: differs this caller uses the weapon class code it returns in eax
Grid_140112B70* INVENTORY_GetGrid(Inventory_140112B70* pInventory, size_t nIndex, const Info* pInfo);   // 0x0000000140285100
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* sub_0000000140286B70(Inventory_140112B70* pInventory);   // 0x0000000140286B70
// iblis: differs the same objects under the type names this unit uses
unsigned short sub_0000000140273EC0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140273EC0
D2ItemsTxt* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_0000000140288380(Inventory_140112B70* pInventory, D2UnitStrc** ppItem);   // 0x0000000140288380
// iblis: differs the same object under the type name this unit uses; the second argument is the out item (null here)

inline int STATES_IsUnitShapeShifted(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags >> 3) & 1;
}

inline D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit)
{
    const int nType = pUnit->nOwnerType;
    const int nId = pUnit->nOwnerId;
    if (nType == 3)
        return sub_000000014006E4F0(nId, nType);
    return sub_000000014006DD30(nId, nType);
}

inline int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType <= 1 && pUnit->pAnimSeq)
        return pUnit->n58;
    return pUnit->mode;
}

__forceinline int COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, Inventory_140112B70* pInventory, int* pWeaponClassId)
{
    if (!pUnit)
        return 0x68746820;
    unsigned int nUnitType = pUnit->dwUnitType;
    unsigned int nClassId = pUnit->dwClassId;
    int& nMode = *pWeaponClassId;
    if (nUnitType <= 1 && pUnit->pAnimSeq)
        nMode = pUnit->n58;
    else
        nMode = pUnit->mode;
    if (pUnit->secondaryFlags & 8)
        sub_0000000140293F90(reinterpret_cast<Unit2D69D0*>(pUnit), reinterpret_cast<int*>(&nUnitType), reinterpret_cast<int*>(&nClassId), &nMode);
    return sub_00000001402D6AE0(reinterpret_cast<Unit*>(pUnit), nUnitType, nClassId, nMode, pInventory, pWeaponClassId, pUnit->tableIndex);
}

inline D2ItemsTxt* ITEMS_GetItemsTxtRecord(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    D2ItemsTxt* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord;
}

inline D2UnitStrc* INVENTORY_GetCompositItem(Inventory_140112B70* pInventory, int nComponent)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    Grid_140112B70* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
        return nullptr;
    D2UnitStrc* pLeftHand = sub_0000000140286B70(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pGrid->pSlots->apItems[i];
        if (!pItem)
            continue;
        const int nType = sub_0000000140273EC0(pItem->tableIndex, pItem->dwClassId);
        if (nType == 2 || nType == 3 || nType == 12)
        {
            if (pItem == pLeftHand)
                return pItem;
        }
        else if (ITEMS_GetItemsTxtRecord(pItem)->nComponent == nComponent)
        {
            return pItem;
        }
    }
    return nullptr;
}

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2StatListStrc* GetExtended(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->nFlags >= 0)
        return nullptr;
    return pStatList;
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return 0;
    const unsigned int nBits = pStatList->aStates[nState >> 5] & (1u << (nState & 31));
    return nBits != 0;
}

// 0x0000000140112B70
unsigned int sub_0000000140112B70(D2UnitStrc* pUnit, unsigned char nComponent)
{
    if (nComponent >= 16)
        return 0x2074696C;

    Inventory_140112B70* pInventory;
    D2UnitStrc* pOwner;
    if (!STATES_IsUnitShapeShifted(pUnit))
        pInventory = sub_000000014027D6D0(pUnit);
    else if (sub_000000014029D900(pUnit, 0x26) && (pUnit->secondaryFlags & 0x400) && (pOwner = CUNIT_GetOwnerUnit(pUnit)) != nullptr)
        pInventory = sub_000000014027D6D0(pOwner);
    else
        pInventory = sub_000000014027D6D0(pUnit);

    int nWeaponClassId;
    const int nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nWeaponClassId);
    const unsigned char nDataSet = pUnit ? pUnit->tableIndex : 0;
    if (nWeaponClass == 0x20776278)
    {
        if (nComponent == 5 || nComponent == 6)
        {
            D2UnitStrc* pItem = INVENTORY_GetCompositItem(pInventory, 5);
            if (!pItem)
                return 0x2074696C;
            D2ItemsTxt* pRecord = sub_000000014025BCE0(nDataSet, pItem->dwClassId);
            if (!pRecord)
                return 0x2074696C;
            return pRecord->dwAltCode2 ? pRecord->dwAltCode2 : pRecord->dwCode;
        }
    }
    else if (nWeaponClass == 0x20776F62 && nComponent == 5)
    {
        return 0x2074696C;
    }

    if (nComponent == 7 && CheckState(pUnit, 101) && sub_0000000140288380(pInventory, nullptr))
        return 0x20687368;

    return 0;
}
