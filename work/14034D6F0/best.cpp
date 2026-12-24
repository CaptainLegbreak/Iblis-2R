#include "D2Assert.h"
#include "D2R/Allocator.h"
#include <cstring>

struct D2UnitStrc_14034D6F0
{
    char pad0[8];
    int nUnitId;
};

struct GameContext_14034D6F0
{
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    virtual void* Slot8();
    virtual void* Slot9();
    virtual void* Slot10();
    virtual void* Slot11();
    virtual void* Slot12();
    virtual void* Slot13();
    virtual void* Slot14();
};

struct ResultObject_14034D6F0
{
    virtual ~ResultObject_14034D6F0() {}
};

struct Owned_14034D6F0
{
    ResultObject_14034D6F0* p;
    ~Owned_14034D6F0() { if (p) delete p; }
};

struct Control_14034D6F0
{
    void** pVtbl;
    int nUses;
    int nWeaks;
    ResultObject_14034D6F0* pObject;
};

extern void* g_00000001417324A8[];   // 0x00000001417324A8
extern void* g_0000000141732530[];   // 0x0000000141732530

struct Node_14034D6F0
{
    Node_14034D6F0* pNext;
    void* pPrev;
    void* pContext;
    void* pCallback;
    char pad20[0x20];
};

struct GameList_14034D6F0
{
    Node_14034D6F0* pHead;
    char pad8[8];
    unsigned long long nCount;
};

struct Game_14034D6F0
{
    char pad0[0x5808];
    GameList_14034D6F0 list;
    char pad1[0x19430 - 0x5808 - sizeof(GameList_14034D6F0)];
    GameContext_14034D6F0* pContext;
};

#pragma pack(push, 1)
struct Packet_14034D6F0
{
    unsigned char aHead[16];
    int nField10;
    unsigned char bField14;
};
#pragma pack(pop)

struct Capture_14034D6F0
{
    volatile int nId;
    char pad0[4];
    void* volatile pField8;
    void* volatile pField10;
    void* volatile pField18;
    unsigned char aBlock20[16];
    volatile int nField30;
    volatile unsigned char bField34;
    char pad34[3];
    void* volatile pField38;
};

struct Callable_14034D6F0
{
    void** pVtbl;
    int nId;
    char padC[4];
    void* pField10;
    void* pField18;
    void* pField20;
    unsigned char aBlock28[16];
    int nField38;
    unsigned char bField3C;
    char pad3D[3];
    void* pField40;
};

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
int sub_000000014034CB80(Game_14034D6F0* pGame, D2UnitStrc_14034D6F0* pPlayer, void* pPacket, bool bSet, void** pp1, void** pp2);   // 0x000000014034CB80

// 0x000000014034D6F0
int sub_000000014034D6F0(Game_14034D6F0* pGame, D2UnitStrc_14034D6F0* pPlayer, const void* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_14034D6F0));
    Packet_14034D6F0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    Packet_14034D6F0 tPacketCopy = tPacket;

    void* pContextResult = pGame->pContext->Slot14();

    void* pLocal69 = nullptr;
    void* pLocal71 = nullptr;
    int nResult = sub_000000014034CB80(pGame, pPlayer, &tPacket, false, &pLocal69, &pLocal71);
    Owned_14034D6F0 owned;
    owned.p = (ResultObject_14034D6F0*)pLocal71;
    if (nResult != 4)
        return nResult;

    int nId = -1;
    if (pPlayer)
        nId = pPlayer->nUnitId;

    IAllocator* pAllocator = GetAllocator();
    Control_14034D6F0* pCtrl = (Control_14034D6F0*)pAllocator->Allocate(0x18, 0x10);
    if (pCtrl)
    {
        pCtrl->pVtbl = g_00000001417324A8;
        pCtrl->nUses = 1;
        pCtrl->nWeaks = 1;
        pCtrl->pObject = owned.p;
        owned.p = nullptr;
    }

    Capture_14034D6F0 capture;
    capture.nId = nId;
    capture.pField8 = &pCtrl->pObject;
    capture.pField10 = pCtrl;
    capture.pField18 = pGame;
    memcpy(capture.aBlock20, tPacketCopy.aHead, 16);
    capture.nField30 = tPacketCopy.nField10;
    capture.bField34 = tPacketCopy.bField14;
    capture.pField38 = pLocal69;

    GameList_14034D6F0* pList = &pGame->list;
    IAllocator* pAllocator2 = sub_0000000140BB4BD0();
    Node_14034D6F0* pNode = (Node_14034D6F0*)pAllocator2->Allocate(0x40, 0x10);
    pNode->pContext = pContextResult;
    pNode->pCallback = (void*)1;

    IAllocator* pAllocator3 = sub_0000000140BB4BD0();
    Callable_14034D6F0* pCallable = (Callable_14034D6F0*)pAllocator3->Allocate(0x48, 0x10);
    if ((void*)pCallable != (void*)&pNode->pCallback)
        pNode->pCallback = (void*)((unsigned long long)pCallable | 1);

    pCallable->pVtbl = g_0000000141732530;
    pCallable->nId = capture.nId;
    pCallable->pField10 = capture.pField8;
    pCallable->pField18 = capture.pField10;
    pCallable->pField20 = capture.pField18;
    memcpy(pCallable->aBlock28, capture.aBlock20, 16);
    pCallable->nField38 = capture.nField30;
    pCallable->bField3C = capture.bField34;
    pCallable->pField40 = capture.pField38;
    capture.pField8 = nullptr;
    capture.pField10 = nullptr;

    Node_14034D6F0* pOld = pList->pHead;
    pNode->pNext = pOld;
    pNode->pPrev = pList;
    pList->pHead = pNode;
    pOld->pPrev = pNode;
    pList->nCount++;

    return 0;
}
