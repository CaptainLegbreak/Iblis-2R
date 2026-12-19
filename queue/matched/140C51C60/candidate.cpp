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
typedef void* (*AllocFn_140C51C60)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140C51C60 { void* pSlot0; AllocFn_140C51C60 pfnAlloc; };

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*DestroyFn_140C51C60)(void* pThis, int nFlags);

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

// Grows the array to hold at least nCount messages (by at least half again), copying the messages over and
// destroying the old ones.
// 0x0000000140C51C60
void sub_0000000140C51C60(Array_0000000140C50B90* pArray, unsigned long long nCount)
{
    if (nCount > pArray->nCapacity)
    {
        unsigned long long nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pArray->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_140C51C60 pfnAlloc = (*(AllocatorVtbl_140C51C60**)pAllocator)->pfnAlloc;
        Message_1411765B0* pData = (Message_1411765B0*)pfnAlloc(pAllocator, nNew * sizeof(Message_1411765B0), 0x10);

        Message_1411765B0* pObject = pData;
        for (Message_1411765B0* p = pArray->pData, *pEnd = pArray->pData + pArray->nSize; p != pEnd; ++p, ++pObject)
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

        for (Message_1411765B0* pEnd = pArray->nSize + pArray->pData, *p = pArray->pData; p != pEnd; ++p)
        {
            ((DestroyFn_140C51C60)p->pVtbl[0])(p, 0);
        }

        if (!pArray->bNotOwned)
        {
            void* pMemory = pArray->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pArray->bNotOwned = 0;
        pArray->pData = pData;
    }
}
