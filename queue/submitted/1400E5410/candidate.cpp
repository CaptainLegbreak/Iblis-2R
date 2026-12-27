#include "D2Assert.h"
#include <cstring>
struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x78 - 0x4C];
    Node_00000001400E7DA0* pNodes;             // 0x78
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;              // 0x148
    // 0x150
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628
extern Unit_00000001400E7DA0* g_0000000141DE5618;   // 0x0000000141DE5618
extern _RTL_SRWLOCK g_0000000141D22F08;   // 0x0000000141D22F08
extern sub_0000000140B4D810_Object g_0000000141D22E70;   // 0x0000000141D22E70
extern _RTL_SRWLOCK g_0000000141D22E68;   // 0x0000000141D22E68
extern sub_0000000140B4D810_Object g_0000000141D22DD0;   // 0x0000000141D22DD0
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPoolArg);   // 0x0000000140B4DC60
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

#pragma pack(push, 1)
struct Packet_1400E5410
{
    unsigned char nHeader;                  // 0x00
    unsigned char bAdd;                     // 0x01
    int nPlayerId;                          // 0x02
    int nCorpseId;                          // 0x06
};
#pragma pack(pop)

static bool HasNode(Unit_00000001400E7DA0* pUnit, int nId)
{
    if (pUnit->nId == nId)
        return true;
    for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return true;
    }
    return false;
}
static Unit_00000001400E7DA0* Find(int nId)
{
    Unit_00000001400E7DA0* pUnit = g_0000000141DE5628;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}
inline void* PoolAlloc(_RTL_SRWLOCK* pLock, sub_0000000140B4D810_Object* pPool)
{
    AcquireSRWLockExclusive(pLock);
    void* p = sub_0000000140B4DC60(pPool);
    ReleaseSRWLockExclusive(pLock);
    return p;
}
inline bool HasCorpse(Unit_00000001400E7DA0* pUnit, int nId)
{
    for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return true;
    }
    return false;
}
inline void ROSTER_AddCorpse(int nPlayerId, int nCorpseId)
{
    Unit_00000001400E7DA0* pEntry = Find(nPlayerId);
    if (!pEntry)
    {
        pEntry = (Unit_00000001400E7DA0*)PoolAlloc(&g_0000000141D22F08, &g_0000000141D22E70);
        D2_ASSERT(pEntry);
        memset(pEntry, 0, 0x150);
        pEntry->pNext = g_0000000141DE5618;
        pEntry->nId = nPlayerId;
        g_0000000141DE5618 = pEntry;
    }
    if (HasCorpse(pEntry, nCorpseId))
        return;
    Node_00000001400E7DA0* pBody = (Node_00000001400E7DA0*)PoolAlloc(&g_0000000141D22E68, &g_0000000141D22DD0);
    D2_ASSERT(pBody);
    memset(pBody, 0, sizeof(*pBody));
    pBody->nId = nCorpseId;
    pBody->pNext = pEntry->pNodes;
    pEntry->pNodes = pBody;
}
inline void ROSTER_RemoveCorpse(int nPlayerId, int nCorpseId)
{
    Node_00000001400E7DA0* pPrevious = nullptr;
    Unit_00000001400E7DA0* pEntry = Find(nPlayerId);
    if (!pEntry)
        return;
    for (Node_00000001400E7DA0* pNode = pEntry->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nCorpseId)
        {
            if (pPrevious)
                pPrevious->pNext = pNode->pNext;
            else
                pEntry->pNodes = pNode->pNext;
            AcquireSRWLockExclusive(&g_0000000141D22E68);
            sub_0000000140B4DDE0(&g_0000000141D22DD0, (char*)pNode);
            ReleaseSRWLockExclusive(&g_0000000141D22E68);
            return;
        }
        pPrevious = pNode;
    }
}

// The packet that adds a corpse to a player's roster entry, or takes one off.
// 0x00000001400E5410
void sub_00000001400E5410(Packet_1400E5410* pPacket)
{
    int nPlayerId = pPacket->nPlayerId;
    int nCorpseId = pPacket->nCorpseId;
    if (pPacket->bAdd)
        ROSTER_AddCorpse(nPlayerId, nCorpseId);
    else
        ROSTER_RemoveCorpse(nPlayerId, nCorpseId);
}
