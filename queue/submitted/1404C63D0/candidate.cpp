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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void Release(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

struct Entry_1404CA600
{
    char aData[0x540];
};
Entry_1404CA600* sub_00000001404CA600(const Entry_1404CA600* pFirst, const Entry_1404CA600* pLast, Entry_1404CA600* pDest);   // 0x00000001404CA600
void sub_00000001404CA580(Entry_1404CA600* pFirst, Entry_1404CA600* pLast);   // 0x00000001404CA580
// iblis: differs the same object under the type this unit uses
Entry_1404CA600* sub_00000001404CA6C0(const Entry_1404CA600* pFirst, const Entry_1404CA600* pLast, Entry_1404CA600* pDest);   // 0x00000001404CA6C0
// iblis: differs the same object under the type this unit uses

struct Array_1415B3BF0
{
    Entry_1404CA600* pData;               // 0x00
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

    __forceinline void SetStorage(Entry_1404CA600* pStorage, unsigned long long nCount)
    {
        pData = pStorage;
        bNotOwned = 0;
        nCapacity = nCount;
    }

    __forceinline Array_1415B3BF0& operator=(const Array_1415B3BF0& tOther)
    {
        if (this != &tOther)
        {
            if (tOther.nSize <= nSize)
            {
                Entry_1404CA600* pEnd = sub_00000001404CA600(tOther.pData, tOther.pData + tOther.nSize, pData);
                sub_00000001404CA580(pEnd, pData + nSize);
                nSize = tOther.nSize;
            }
            else if (tOther.nSize <= nCapacity)
            {
                Entry_1404CA600* pEnd = sub_00000001404CA600(tOther.pData, tOther.pData + nSize, pData);
                sub_00000001404CA6C0(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
                nSize = tOther.nSize;
            }
            else
            {
                sub_00000001404CA580(pData, pData + nSize);
                if (!bNotOwned)
                {
                    void* pMemory = pData;
                    Release(pMemory);
                    pData = nullptr;
                }
                const unsigned long long nCount = tOther.nSize;
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                auto pfnAlloc = pAllocator->pVtbl->Alloc;
                Entry_1404CA600* pNew = static_cast<Entry_1404CA600*>(pfnAlloc(pAllocator, nCount * sizeof(Entry_1404CA600), 8));
                sub_00000001404CA6C0(tOther.pData, tOther.pData + tOther.nSize, pNew);
                nSize = tOther.nSize;
                SetStorage(pNew, tOther.nSize);
            }
        }
        return *this;
    }
};
extern Array_1415B3BF0 g_00000001419F9630;   // 0x00000001419F9630

// Copies an array of 0x540-byte entries over the global one. The first parameter, the global itself at every call, was
// dropped by the link.
// 0x00000001404C63D0
Array_1415B3BF0* sub_00000001404C63D0(Array_1415B3BF0* pUnused, const Array_1415B3BF0* pOther)
{
    return &(g_00000001419F9630 = *pOther);
}
