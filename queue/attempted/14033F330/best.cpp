#include "D2Assert.h"
// Handles a 9-byte client packet (id, slot below 6, value): validates it with 0x14033D020, then applies it to the
// unit's first empty entry with no owner (0x14033E820). Returns 0 on success, 1 when no entry fits, 2 for a bad
// slot and 3 for a bad size.
#pragma pack(push, 1)
struct Packet_14033F330
{
    unsigned char nId;                      // 0x00
    unsigned int nSlot;                     // 0x01
    unsigned int nValue;                    // 0x05
};
#pragma pack(pop)
struct Item_14033F330
{
    unsigned short nType;                   // 0x00
};
struct Entry_14033F330
{
    Item_14033F330* pItem;                  // 0x00
    Entry_14033F330* pNext;                 // 0x08
    char aUnk10[0x34];
    int nOwner;                             // 0x44
};
struct List_14033F330
{
    Entry_14033F330* pFirst;                // 0x00
};
struct D2UnitStrc;
struct D2GameStrc;
struct Unit_14033F330
{
    char aUnk000[0x100];
    List_14033F330* pList;                  // 0x100
};
int sub_000000014033D020(D2GameStrc* pGame, Unit_14033F330* pUnit, unsigned int nSlot, unsigned int nValue);   // 0x000000014033D020
int sub_000000014033E820(D2GameStrc* pGame, Unit_14033F330* pUnit, unsigned int nSlot, unsigned int nValue, Entry_14033F330* pEntry, int nUnused1, int nUnused2);   // 0x000000014033E820
// 0x000000014033F330
int sub_000000014033F330(D2GameStrc* pGame, Unit_14033F330* pUnit, const Packet_14033F330* pPacket, int nSize)
{
    int nResult;
    if (nSize != 9)
        nResult = 3;
    else
    {
        unsigned int nSlot = pPacket->nSlot;
        unsigned int nValue = pPacket->nValue;
        if (nSlot >= 6)
            nResult = 2;
        else
        {
            nResult = sub_000000014033D020(pGame, pUnit, nSlot, nValue);
            if (!nResult)
            {
                D2_ASSERT(pUnit);
                Entry_14033F330* pFound = nullptr;
                if (pUnit->pList)
                {
                    for (Entry_14033F330* pEntry = pUnit->pList->pFirst; pEntry; pEntry = pEntry->pNext)
                    {
                        if (pEntry->pItem->nType == 0 && pEntry->nOwner == -1)
                        {
                            pFound = pEntry;
                            break;
                        }
                    }
                }
                if (pFound)
                    nResult = sub_000000014033E820(pGame, pUnit, nSlot, nValue, pFound, 0, 0);
                else
                    nResult = 1;
            }
        }
    }
    return nResult;
}
