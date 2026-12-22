extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// The control block of a shared reference.
struct RefCount_140CA6CF0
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
void sub_0000000140CA8080(Tree* pTree);   // 0x0000000140CA8080

struct Owner_140CA6C30;
void sub_0000000140CA6C30(Owner_140CA6C30* pThis);   // 0x0000000140CA6C30

inline void Release_140CA6CF0(RefCount_140CA6CF0* pRef)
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

extern const char g_00000001417938B8[];   // 0x00000001417938B8

struct Object_140CA6CF0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char aTree[0x20];                       // 0x18
    void* pShared;                          // 0x38
    RefCount_140CA6CF0* pRef;               // 0x40
};

// Destructor body: resets the shared reference at 0x38, destroys the base part, then the (empty) reference and the
// tree at 0x18.
// 0x0000000140CA6CF0
void sub_0000000140CA6CF0(Object_140CA6CF0* pThis)
{
    pThis->pVtbl = g_00000001417938B8;
    RefCount_140CA6CF0* pOld = pThis->pRef;
    pThis->pShared = nullptr;
    pThis->pRef = nullptr;
    Release_140CA6CF0(pOld);
    sub_0000000140CA6C30((Owner_140CA6C30*)pThis);
    Release_140CA6CF0(pThis->pRef);
    sub_0000000140CA8080((Tree*)pThis->aTree);
}
