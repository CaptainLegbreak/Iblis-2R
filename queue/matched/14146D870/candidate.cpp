extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// The control block of a shared reference.
struct RefCount_14146D870
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();      // 0x10
    virtual void Destroy();      // 0x18
    volatile long nUses;         // 0x08
    volatile long nWeaks;        // 0x0C
};

struct Tree
{
    void* pRoot;
    char unk0x08[0x20];
};
void sub_00000001400E8000(Tree* pTree);   // 0x00000001400E8000

struct Object_1412B8BE0;
void sub_00000001412B8BE0(Object_1412B8BE0* pThis);   // 0x00000001412B8BE0

inline void Release_14146D870(RefCount_14146D870* pRef)
{
    if (pRef)
    {
        if (_InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
        {
            pRef->Dispose();
            long n = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
            if (n - 1 == 0)
                pRef->Destroy();
        }
    }
}

struct Object_14146D870
{
    void* pUnknown00;                       // 0x00
    Tree tTree;                             // 0x08
    void* pShared30;                        // 0x30
    RefCount_14146D870* pRef38;             // 0x38
    char aMember40[0x88];                   // 0x40 (destroyed by 1412B8BE0)
    void* pSharedC8;                        // 0xC8
    RefCount_14146D870* pRefD0;             // 0xD0
};

// Destructor body: drops the two shared references, destroys the member at 0x40 and then the tree at 0x08.
// 0x000000014146D870
void sub_000000014146D870(Object_14146D870* pThis)
{
    Release_14146D870(pThis->pRefD0);
    sub_00000001412B8BE0((Object_1412B8BE0*)pThis->aMember40);
    Release_14146D870(pThis->pRef38);
    sub_00000001400E8000(&pThis->tTree);
}
