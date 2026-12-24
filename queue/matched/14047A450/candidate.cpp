struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void* pSlot2;
    void* pSlot3;
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void Release(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

struct Entry_14047E1D0
{
    char aData[0x540];
};
Entry_14047E1D0* sub_000000014047E1D0(const Entry_14047E1D0* pFirst, const Entry_14047E1D0* pLast, Entry_14047E1D0* pDest);   // 0x000000014047E1D0
void sub_000000014047E150(Entry_14047E1D0* pFirst, Entry_14047E1D0* pLast);   // 0x000000014047E150
// iblis: differs the same object under the type this unit uses
Entry_14047E1D0* sub_000000014047E290(const Entry_14047E1D0* pFirst, const Entry_14047E1D0* pLast, Entry_14047E1D0* pDest);   // 0x000000014047E290
// iblis: differs the same object under the type this unit uses

struct Array_141525470
{
    Entry_14047E1D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;      // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityBits;           // 0x10
    };

    __forceinline void SetStorage(Entry_14047E1D0* pStorage, unsigned long long nCount)
    {
        pData = pStorage;
        bNotOwned = 0;
        nCapacity = nCount;
    }

    __forceinline Array_141525470& operator=(const Array_141525470& tOther)
    {
        if (this != &tOther)
        {
            if (tOther.nSize <= nSize)
            {
                Entry_14047E1D0* pEnd = sub_000000014047E1D0(tOther.pData, tOther.pData + tOther.nSize, pData);
                sub_000000014047E150(pEnd, pData + nSize);
                nSize = tOther.nSize;
            }
            else if (tOther.nSize <= nCapacity)
            {
                Entry_14047E1D0* pEnd = sub_000000014047E1D0(tOther.pData, tOther.pData + nSize, pData);
                sub_000000014047E290(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
                nSize = tOther.nSize;
            }
            else
            {
                sub_000000014047E150(pData, pData + nSize);
                if (!bNotOwned)
                {
                    void* pMemory = pData;
                    Release(pMemory);
                    pData = nullptr;
                }
                const unsigned long long nCount = tOther.nSize;
                IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
                auto pfnAlloc = pAllocator->pVtbl->Alloc;
                Entry_14047E1D0* pNew = static_cast<Entry_14047E1D0*>(pfnAlloc(pAllocator, nCount * sizeof(Entry_14047E1D0), 8));
                sub_000000014047E290(tOther.pData, tOther.pData + tOther.nSize, pNew);
                nSize = tOther.nSize;
                SetStorage(pNew, tOther.nSize);
            }
        }
        return *this;
    }
};
extern Array_141525470 g_000000014190A440;   // 0x000000014190A440

// Copies an array of 0x540-byte entries over the global one. The first parameter, the global itself at every call, was
// dropped by the link.
// 0x000000014047A450
Array_141525470* sub_000000014047A450(Array_141525470* pUnused, const Array_141525470* pOther)
{
    return &(g_000000014190A440 = *pOther);
}
