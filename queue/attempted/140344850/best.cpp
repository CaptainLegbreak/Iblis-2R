#include "D2Assert.h"
#include <cstring>

struct Room;
struct ItemData
{
    unsigned char aUnk00[0x18];
    unsigned int flags;              // 0x18
};
struct D2UnitStrc
{
    int type;                        // 0x00
    unsigned int classId;            // 0x04
    unsigned int nId;                // 0x08
    int mode;                        // 0x0C
    ItemData* data;                  // 0x10
    unsigned char aUnk18[0x10C];
    unsigned int dwFlags;            // 0x124
    unsigned int dwFlagsEx;          // 0x128
    unsigned char aUnk12C[0x2C];
    D2UnitStrc* pNext;               // 0x158
    unsigned char aUnk160[0x5D];
    unsigned char tableIndex;        // 0x1BD
};
struct D2GameStrc
{
    unsigned char aUnk000[0x106];
    unsigned char nItemsTxtVersion;  // 0x106
};
struct Inventory
{
    unsigned int dwSignature;        // 0x00
    unsigned char aUnk04[0x48];
    unsigned int nItemCount;         // 0x4C
};
struct Record_14025BCE0
{
    unsigned char aUnk000[0x147];
    unsigned char hasInventory;      // 0x147
    unsigned char aUnk148[0x78];
};
struct Record
{
    unsigned char data[0x120];
};

// A packet that uses an item by its id.
#pragma pack(push, 1)
struct UseItemPacket_140344850
{
    unsigned char nPacketId;         // 0x00
    unsigned int nItemId;            // 0x01
    unsigned int nAction;            // 0x05
};
#pragma pack(pop)
struct Reference_140344850
{
    int nType;                       // 0x00
    int nIndex;                      // 0x04
    unsigned short nWord08;          // 0x08
    unsigned short nWord0A;          // 0x0A
    unsigned int nAction;            // 0x0C
};
struct Result_140344850
{
    int nType;                       // 0x00
    int nIndex;                      // 0x04
    unsigned long long nTarget;      // 0x08
};

void sub_00000001402E1A40(unsigned char version, int id, void* unused, Record* output);   // 0x00000001402E1A40
bool sub_0000000140321300(D2UnitStrc* pUnit, void* pContext, D2UnitStrc* pOther, void* pData, unsigned long long nCount);   // 0x0000000140321300
D2UnitStrc** sub_0000000140377260(int nType, D2GameStrc* pGame, unsigned int nId);   // 0x0000000140377260
void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int bHasItems, int nEvent, int nType, int nIndex,
                          int nAction, int nTarget);   // 0x00000001403923A0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void* GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014027D6D0

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nType, unsigned int nId)
{
    D2UnitStrc** ppFirst = sub_0000000140377260(nType, pGame, nId);
    if (!ppFirst)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppFirst; pUnit; pUnit = pUnit->pNext)
        if (pUnit->nId == nId)
            return pUnit;
    return nullptr;

}
inline void ClearItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->type == 4 && pItem->data)
        pItem->data->flags &= ~dwFlag;
}
inline int HasInventoryValue(D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    if (!pRecord)
        return 0;
    return pRecord->hasInventory;
}
inline int HasInventory(D2UnitStrc* pItem)
{
    if (pItem->type != 4)
        return 0;
    return HasInventoryValue(pItem);
}
inline unsigned int GetInventoryItemCount(Inventory* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return 0;
    return pInventory->nItemCount;
}
inline void SetSecondaryFlag(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (pUnit)
        pUnit->dwFlagsEx |= dwFlag;
}
inline void MarkForUpdate(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    SetSecondaryFlag(pUnit, 1);
    if (pUnit->type == 0)
        SetSecondaryFlag(pUnit, 2);
}

inline unsigned int ReadPacket(const UseItemPacket_140344850* pPacket, unsigned int* pItemId)
{
    const UseItemPacket_140344850 tPacket = *pPacket;
    *pItemId = tPacket.nItemId;
    return tPacket.nAction < 11 ? tPacket.nAction : 0;
}

inline void LoadRecord(unsigned char nVersion, int nId)
{
    Record tRecord;
    sub_00000001402E1A40(nVersion, nId, nullptr, &tRecord);
}

struct Bytes_140344850 { unsigned char a[9]; };
struct Result2_140344850 : Result_140344850 { };
inline unsigned int ReadBytes(const void* p, unsigned int* pItemId)
{
    unsigned char aBytes[9];
    memcpy(aBytes, p, 9);
    *pItemId = *(const unsigned int*)&aBytes[1];
    const unsigned int n = *(const unsigned int*)&aBytes[5];
    return n < 11 ? n : 0;
}

// Handles the packet with which a player uses an item.
// 0x0000000140344850
int sub_0000000140344850(D2GameStrc* pGame, D2UnitStrc* pPlayer, const UseItemPacket_140344850* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(UseItemPacket_140344850));
    unsigned int nItemId;
    unsigned int nAction = 0;
    {
        const Bytes_140344850 tBytes = *(const Bytes_140344850*)pPacket;
        nItemId = *(const unsigned int*)&tBytes.a[1];
        if (*(const unsigned int*)&tBytes.a[5] < 11)
            nAction = *(const unsigned int*)&tBytes.a[5];
    }
    Reference_140344850 tReference = { 1, 0xFF, (unsigned short)nAction, 0, nAction };
    Result_140344850 tResult = { 4, 0xFF, 0 };
    Record tRecord;
    sub_00000001402E1A40(pGame->nItemsTxtVersion, 2, nullptr, &tRecord);
    if (!sub_0000000140321300(pPlayer, &tReference, (D2UnitStrc*)&tResult, &nItemId, 1))
        return 1;
    D2UnitStrc* pItem = FindUnit(pGame, 4, nItemId);
    int bHasItems = 0;
    if (pItem && pItem->type == 4)
    {
        ClearItemFlag(pItem, 0x4000);
        if (HasInventory(pItem) && GetInventoryItemCount((Inventory*)GetPlayerData(pItem)) > 0)
            bHasItems = 1;
    }
    sub_00000001403923A0(pGame, pPlayer, pItem, bHasItems, 0x10, tResult.nType, tResult.nIndex, tReference.nAction, (int)tResult.nTarget);
    sub_00000001402AA2B0(pPlayer);
    MarkForUpdate(pPlayer);
    return 0;
}
