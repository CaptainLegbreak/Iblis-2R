// iblis: std:c++17
// Client packet: a player's request to a townsperson. Runs it now; when it has to wait (result 4), queues the same
// request on the game's deferred list, stamped with the game's current frame.
#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};

struct IGameClock
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual long long GetFrame();           // 0x70
};

struct DeferredNode;
struct DeferredList
{
    DeferredNode* pNext;                    // 0x00
    DeferredNode* pPrev;                    // 0x08
    unsigned long long nCount;              // 0x10
};

struct D2GameStrc
{
    char p00[0x5808];
    DeferredList tDeferred;                 // 0x5808
    char p5820[0x19430 - 0x5820];
    IGameClock* pClock;                     // 0x19430
};

struct Point16
{
    unsigned short nX;
    unsigned short nY;
};

#pragma pack(push, 1)
struct D2GSPacketClt
{
    unsigned char nHeader;                  // 0x00
    int n01;                                // 0x01
    int n05;                                // 0x05
    int nNpcGUID;                           // 0x09
    unsigned short n0D;                     // 0x0D
    unsigned short n0F;                     // 0x0F
    unsigned short n11;                     // 0x11
    unsigned short n13;                     // 0x13
    unsigned char n15;                      // 0x15
    unsigned char n16;                      // 0x16
    unsigned char n17;                      // 0x17
};
#pragma pack(pop)

struct DeferredCapture
{
    int nUnitId;                            // 0x00
    D2GameStrc* pGame;                      // 0x08
    D2GSPacketClt tPacket;                  // 0x10
};

struct DeferredBox
{
    const void* pVtbl;                      // 0x00
    DeferredCapture tCapture;               // 0x08
};

struct DeferredHolder
{
    unsigned long long nTagged;             // 0x00: heap pointer | 1, or 1 while empty
};

struct DeferredNode
{
    DeferredNode* pNext;                    // 0x00
    void* pPrev;                            // 0x08
    long long nFrame;                       // 0x10
    DeferredHolder tHolder;                 // 0x18
    char p20[0x20];
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern void* g_0000000141645D48[];   // 0x0000000141645D48
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
int sub_0000000140371AA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, int nArg4, int nArg5, Point16 tArg6, int nArg7, Point16 tArg8, int nArg9, bool bArg10, bool bArg11);   // 0x0000000140371AA0

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline void Construct(DeferredHolder* pThis, DeferredCapture tCapture)
{
    pThis->nTagged = 1;
    DeferredBox* pBox = static_cast<DeferredBox*>(sub_0000000140B3AC60()->Alloc(0x30, 0x10));
    if (static_cast<void*>(pBox) != static_cast<void*>(pThis))
        pThis->nTagged = reinterpret_cast<unsigned long long>(pBox) | 1;
    pBox->tCapture = tCapture;
    pBox->pVtbl = g_0000000141645D48;
}

// 0x0000000140303D20
int sub_0000000140303D20(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pPacket, int nPacketSize)
{
    D2_ASSERT(nPacketSize == sizeof(D2GSPacketClt));
    D2GSPacketClt tPacket = *reinterpret_cast<D2GSPacketClt*>(pPacket);
    D2GSPacketClt* volatile pKeep = &tPacket;
    (void)pKeep;
    const long long nFrame = pGame->pClock->GetFrame();
    const Point16 tA = {tPacket.n0D, tPacket.n0F};
    const Point16 tB = {tPacket.n11, tPacket.n13};
    D2UnitStrc* pNpc = sub_0000000140377F60(pPlayer, tPacket.nNpcGUID);
    const int nResult = sub_0000000140371AA0(pGame, pPlayer, pNpc, tPacket.n05, tPacket.n16, tB, tPacket.n15, tA, tPacket.n01, tPacket.n17 & 1, false);
    if (nResult != 4)
        return nResult;

    DeferredList* pList = &pGame->tDeferred;
    DeferredCapture tCapture;
    tCapture.nUnitId = UNITS_GetUnitId(pPlayer);
    tCapture.pGame = pGame;
    tCapture.tPacket = tPacket;
    DeferredNode* pNode = static_cast<DeferredNode*>(sub_0000000140B3AC60()->Alloc(0x40, 0x10));
    pNode->nFrame = nFrame;
    Construct(&pNode->tHolder, tCapture);
    pNode->pNext = pList->pNext;
    pNode->pPrev = pList;
    pList->pNext = pNode;
    reinterpret_cast<DeferredList*>(pNode->pNext)->pPrev = pNode;
    ++pList->nCount;
    return 0;
}
