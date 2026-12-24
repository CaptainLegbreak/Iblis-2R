// Resets an object's two shared references (+0x248 and +0x258), clears its flag at +0x241, empties its tables at
// +0x190 and +0x1A0 and calls slot 4 of the member at +0x210.

#include <intrin.h>

struct RefCountBase_1412ED900
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1412ED900
{
    void* pObject;   // 0x00
    RefCountBase_1412ED900* pRep;   // 0x08

    void Reset()
    {
        RefCountBase_1412ED900* pOld = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Tables_141310F40;
void sub_0000000141310F40(Tables_141310F40* pThis);   // 0x0000000141310F40
struct Table_1382790;
void sub_00000001412F3F40(Table_1382790* p);   // 0x00000001412F3F40

struct Listener_1412ED900
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Reset();
};

struct Owner_1412ED900
{
    unsigned char pad0x0[0x190];
    Tables_141310F40* pTables;   // 0x190
    unsigned char pad0x198[0x8];
    unsigned char tTable[0x70];   // 0x1A0
    Listener_1412ED900 tListener;   // 0x210
    unsigned char pad0x218[0x31];
    unsigned char bActive;   // 0x241
    SharedPtr_1412ED900 tFirst;   // 0x248
    SharedPtr_1412ED900 tSecond;   // 0x258
};

// 0x00000001412ED900
void sub_00000001412ED900(Owner_1412ED900* pThis)
{
    pThis->bActive = 0;
    pThis->tFirst.Reset();
    pThis->tSecond.Reset();
    sub_0000000141310F40(pThis->pTables);
    sub_00000001412F3F40(reinterpret_cast<Table_1382790*>(pThis->tTable));
    pThis->tListener.Reset();
}
