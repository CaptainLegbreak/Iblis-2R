// Resize of an array whose elements are small arrays of 150 ints kept inline until they grow.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void FreeMemory_1402EBE30(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

typedef void* (*AllocateFn_1402EBE30)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1402EBE30 { void* pSlot0; AllocateFn_1402EBE30 pfnAllocate; };

typedef unsigned int Element_14024D5D0;
struct Array_14024D5D0
{
    Element_14024D5D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63; // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };
};
void sub_000000014024D5D0(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0

struct SmallArray_1402EBE30
{
    Array_14024D5D0 tArray;                 // 0x00
    Element_14024D5D0 aInline[150];         // 0x18

    void Construct()
    {
        tArray.pData = aInline;
        tArray.nSize = 0;
        tArray.nCapacity = 150;
        tArray.bNotOwned = 1;
    }

    void Destroy()
    {
        if (!tArray.bNotOwned)
        {
            FreeMemory_1402EBE30(tArray.pData);
            tArray.pData = nullptr;
        }
    }
};

struct Array_1402EBE30
{
    SmallArray_1402EBE30* pData;            // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63; // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };
};

// 0x00000001402EBE30
void sub_00000001402EBE30(Array_1402EBE30* pThis, unsigned long long nNewSize)
{
    if (nNewSize < pThis->nSize)
    {
        SmallArray_1402EBE30* pLast = pThis->pData + pThis->nSize;
        SmallArray_1402EBE30* pFirst = pThis->pData + nNewSize;
        if (pFirst != pLast)
        {
            for (SmallArray_1402EBE30* p = pFirst; p != pLast; ++p)
            {
                p->Destroy();
            }
            pThis->nSize = pFirst - pThis->pData;
        }
    }
    else if (nNewSize > pThis->nSize)
    {
        if (nNewSize > pThis->nCapacity)
        {
            unsigned long long nCapacity = pThis->nCapacity + pThis->nCapacity / 2;
            if (nCapacity < nNewSize)
            {
                nCapacity = nNewSize;
            }
            pThis->nCapacity = nCapacity;

            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            AllocateFn_1402EBE30 pfnAllocate = (*(AllocatorVtbl_1402EBE30**)pAllocator)->pfnAllocate;
            SmallArray_1402EBE30* pNew = (SmallArray_1402EBE30*)pfnAllocate(pAllocator, nCapacity * sizeof(SmallArray_1402EBE30), 16);

            SmallArray_1402EBE30* pDest = pNew;
            for (SmallArray_1402EBE30* p = pThis->pData, *pEnd = pThis->pData + pThis->nSize; p != pEnd; ++p, ++pDest)
            {
                pDest->Construct();
                sub_000000014024D5D0(&pDest->tArray, &p->tArray);
            }

            for (SmallArray_1402EBE30* p = pThis->pData, *pEnd = pThis->pData + pThis->nSize; p != pEnd; ++p)
            {
                p->Destroy();
            }

            if (!pThis->bNotOwned)
            {
                FreeMemory_1402EBE30(pThis->pData);
            }
            pThis->pData = pNew;
            pThis->bNotOwned = 0;
        }

        for (SmallArray_1402EBE30* p = pThis->pData + pThis->nSize, *pEnd = pThis->pData + nNewSize; p != pEnd; ++p)
        {
            p->Construct();
        }
        pThis->nSize = nNewSize;
    }
}
