extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// The control block of a shared reference.
struct RefCount_1414FBEA0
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
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0

struct Object_14133F6A0;
void sub_000000014133F6A0(Object_14133F6A0* pThis);   // 0x000000014133F6A0

inline void Release_1414FBEA0(RefCount_1414FBEA0* pRef)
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

struct Object_1414FBEA0
{
    void* pUnknown00;                       // 0x00
    Tree tTree;                             // 0x08
    void* pShared30;                        // 0x30
    RefCount_1414FBEA0* pRef38;             // 0x38
    char aMember40[0x88];                   // 0x40 (destroyed by 14133F6A0)
    void* pSharedC8;                        // 0xC8
    RefCount_1414FBEA0* pRefD0;             // 0xD0
};

// Destructor body: drops the two shared references, destroys the member at 0x40 and then the tree at 0x08.
// 0x00000001414FBEA0
void sub_00000001414FBEA0(Object_1414FBEA0* pThis)
{
    Release_1414FBEA0(pThis->pRefD0);
    sub_000000014133F6A0((Object_14133F6A0*)pThis->aMember40);
    Release_1414FBEA0(pThis->pRef38);
    sub_00000001401046B0(&pThis->tTree);
}
