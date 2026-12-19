extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void* (*AllocFn_140C501A0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140C501A0 { void* pSlot0; AllocFn_140C501A0 pfnAlloc; };

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*DestroyFn_140C501A0)(void* pThis, int nFlags);

struct Message_1411765B0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1411765B0* pFrom);   // 0x00000001411765B0
};

// Repeated field of messages: the capacity's top bit marks storage it does not own.
struct Array_0000000140C50B90
{
    Message_1411765B0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

inline void Steal_140C501A0(Array_0000000140C50B90* pThis, Array_0000000140C50B90* pOther)
{
    pThis->bNotOwned = 0;
    pThis->pData = pOther->pData;
    pThis->nSize = pOther->nSize;
    pThis->nCapacity = pOther->nCapacity;
    pOther->nCapacity = 0;
    pOther->pData = 0;
    pOther->nSize = 0;
}

inline void CopyFrom_140C501A0(Array_0000000140C50B90* pThis, Message_1411765B0* pBegin, Message_1411765B0* pEnd)
{
    long long nCount = pEnd - pBegin;
    if ((unsigned long long)nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_140C501A0 pfnAlloc = (*(AllocatorVtbl_140C501A0**)pAllocator)->pfnAlloc;
        pThis->pData = (Message_1411765B0*)pfnAlloc(pAllocator, nCount * sizeof(Message_1411765B0), 0x10);
        pThis->nCapacity = nCount;
        pThis->bNotOwned = 0;
    }
    Message_1411765B0* pObject = pThis->pData;
    for (Message_1411765B0* p = pBegin; p != pEnd; ++p, ++pObject)
    {
        pObject->pVtbl = g_00000001417CBF80;
        pObject->pMetadata = nullptr;
        pObject->nCachedSize = 0;
        pObject->n18 = 0;
        pObject->n1C = 0;
        pObject->n20 = 0;
        memset(pObject->aHasBits, 0, sizeof(pObject->aHasBits));
        pObject->MergeFrom(p);
    }
    pThis->nSize = nCount;
}

// Takes over another message array: storage the other array owns is moved across and the other array left empty;
// storage it only borrows is copied message by message into storage of this array.
// 0x0000000140C501A0
void sub_0000000140C501A0(Array_0000000140C50B90* pThis, Array_0000000140C50B90* pOther)
{
    if (pOther->bNotOwned)
    {
        pThis->nSize = 0;
        CopyFrom_140C501A0(pThis, pOther->pData, pOther->pData + pOther->nSize);
    }
    else
        Steal_140C501A0(pThis, pOther);
}
