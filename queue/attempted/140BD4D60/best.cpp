extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void* (*AllocFn_140BD4D60)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140BD4D60 { void* pSlot0; AllocFn_140BD4D60 pfnAlloc; };

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*DestroyFn_140BD4D60)(void* pThis, int nFlags);

struct Message_1410F2100
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1410F2100* pFrom);   // 0x00000001410F2100
};

// Repeated field of messages: the capacity's top bit marks storage it does not own.
struct Array_0000000140BD5750
{
    Message_1410F2100* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

inline void Steal_140BD4D60(Array_0000000140BD5750* pThis, Array_0000000140BD5750* pOther)
{
    pThis->bNotOwned = 0;
    pThis->pData = pOther->pData;
    pThis->nSize = pOther->nSize;
    pThis->nCapacity = pOther->nCapacity;
    pOther->nCapacity = 0;
    pOther->pData = 0;
    pOther->nSize = 0;
}

inline void CopyFrom_140BD4D60(Array_0000000140BD5750* pThis, Message_1410F2100* pBegin, Message_1410F2100* pEnd)
{
    long long nCount = pEnd - pBegin;
    if ((unsigned long long)nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_140BD4D60 pfnAlloc = (*(AllocatorVtbl_140BD4D60**)pAllocator)->pfnAlloc;
        pThis->pData = (Message_1410F2100*)pfnAlloc(pAllocator, nCount * sizeof(Message_1410F2100), 0x10);
        pThis->nCapacity = nCount;
        pThis->bNotOwned = 0;
    }
    Message_1410F2100* pObject = pThis->pData;
    for (Message_1410F2100* p = pBegin; p != pEnd; ++p, ++pObject)
    {
        pObject->pVtbl = g_00000001416DE220;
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
// 0x0000000140BD4D60
void sub_0000000140BD4D60(Array_0000000140BD5750* pThis, Array_0000000140BD5750* pOther)
{
    if (pOther->bNotOwned)
    {
        pThis->nSize = 0;
        CopyFrom_140BD4D60(pThis, pOther->pData, pOther->pData + pOther->nSize);
    }
    else
        Steal_140BD4D60(pThis, pOther);
}
