// Resets an object's two shared references (+0x248 and +0x258), clears its flag at +0x241, empties its tables at
// +0x190 and +0x1A0 and calls slot 4 of the member at +0x210.

#include <intrin.h>

struct RefCountBase_14137C150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_14137C150
{
    void* pObject;   // 0x00
    RefCountBase_14137C150* pRep;   // 0x08

    void Reset()
    {
        RefCountBase_14137C150* pOld = pRep;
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

struct Tables_14139FDA0;
void sub_000000014139FDA0(Tables_14139FDA0* pThis);   // 0x000000014139FDA0
struct Table_1382790;
void sub_0000000141382790(Table_1382790* p);   // 0x0000000141382790

struct Listener_14137C150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Reset();
};

struct Owner_14137C150
{
    unsigned char pad0x0[0x190];
    Tables_14139FDA0* pTables;   // 0x190
    unsigned char pad0x198[0x8];
    unsigned char tTable[0x70];   // 0x1A0
    Listener_14137C150 tListener;   // 0x210
    unsigned char pad0x218[0x29];
    unsigned char bActive;   // 0x241
    SharedPtr_14137C150 tFirst;   // 0x248
    SharedPtr_14137C150 tSecond;   // 0x258
};

// 0x000000014137C150
void sub_000000014137C150(Owner_14137C150* pThis)
{
    pThis->bActive = 0;
    pThis->tFirst.Reset();
    pThis->tSecond.Reset();
    sub_000000014139FDA0(pThis->pTables);
    sub_0000000141382790(reinterpret_cast<Table_1382790*>(pThis->tTable));
    pThis->tListener.Reset();
}
