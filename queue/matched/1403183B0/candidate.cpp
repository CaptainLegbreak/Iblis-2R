#include "D2Assert.h"
#include <new>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);   // 0x08
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char pad00C[0x11C];
    unsigned int secondaryFlags;                  // 0x128
};
struct D2PlayerPetInfoStrc
{
    int nPetType;                           // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};
struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;                    // 0x00
    int nPetId;                             // 0x04
    D2PlayerPetInfoStrc tInfo;              // 0x08
    char pad14[4];
    D2PlayerPetNodeStrc* pNext;             // 0x18
};
struct D2PlayerPetEntryStrc;
struct D2PlayerPetGroupStrc
{
    unsigned char pad0000[0x4];
    int nMax;                               // 0x04
    int nCount;                             // 0x08
    char pad0C[4];
    D2PlayerPetEntryStrc* pEntries;         // 0x10
};
struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;             // 0x00
    int nCount;                             // 0x08
    int nMax;                               // 0x0C
    D2PlayerPetGroupStrc* pGroup;           // 0x10
    D2PlayerPetEntryStrc* pNext;     // 0x18
};
void sub_0000000140318D70(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140318D70
void sub_0000000140316BB0(D2GameStrc* pGame, int nPetId);   // 0x0000000140316BB0
void sub_0000000140317850(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int nDelta);   // 0x0000000140317850

inline int GetUnitId(D2UnitStrc* pUnit) { unsigned int nId = 0xFFFFFFFF; if (pUnit) nId = pUnit->dwUnitId; return nId; }
inline int TestFlagEx(D2UnitStrc* pUnit, unsigned int nFlag) { if (!pUnit) return false; return (pUnit->secondaryFlags & nFlag) != 0; }

// Lets the oldest pets go until there is room for one more.
inline void MakeRoom(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry)
{
    if (pEntry->pGroup)
    {
        D2PlayerPetGroupStrc* pGroup = pEntry->pGroup;
        if (pEntry->nCount >= pEntry->nMax || pGroup->nCount >= pGroup->nMax)
        {
            sub_0000000140317850(pGame, pPlayer, pEntry, -1);
            D2PlayerPetEntryStrc* pOther = pGroup->pEntries;
            while (pOther && pGroup->nCount >= pGroup->nMax)
            {
                if (pOther != pEntry)
                    sub_0000000140317850(pGame, pPlayer, pOther, -1);
                pOther = pOther->pNext;
            }
        }
        return;
    }
    if (pEntry->nCount >= pEntry->nMax)
        sub_0000000140317850(pGame, pPlayer, pEntry, -1);
}
inline D2PlayerPetNodeStrc* NewPet()
{
    sub_000000014075F1C0();
    return new (reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Alloc(sizeof(D2PlayerPetNodeStrc), 16)) D2PlayerPetNodeStrc();
}

// Adds a pet to its kind's list; false when the player may have none of the kind.
// 0x00000001403183B0
bool sub_00000001403183B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, D2UnitStrc* pPet, void* pUnused, D2PlayerPetInfoStrc* pInfo)
{
    if (pEntry->nMax == 0)
    {
        sub_0000000140318D70(pGame, pPlayer);
        if (pEntry->nMax == 0)
        {
            sub_0000000140316BB0(pGame, GetUnitId(pPet));
            return false;
        }
    }
    MakeRoom(pGame, pPlayer, pEntry);
    D2PlayerPetNodeStrc* pLast = pEntry->pPets;
    if (pLast)
    {
        while (pLast->pNext)
            pLast = pLast->pNext;
    }
    D2PlayerPetNodeStrc* pNode = NewPet();
    pNode->nPetId = GetUnitId(pPet);
    pNode->tInfo.nPetType = pInfo->nPetType;
    pNode->tInfo.n04 = pInfo->n04;
    pNode->tInfo.n08 = pInfo->n08;
    if (TestFlagEx(pPlayer, 0x10000000))
        pNode->nFlags |= 2;
    if (pLast)
        pLast->pNext = pNode;
    else
        pEntry->pPets = pNode;
    ++pEntry->nCount;
    if (pEntry->pGroup)
        ++pEntry->pGroup->nCount;
    return true;
}
