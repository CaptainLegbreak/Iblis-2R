// Resize of an array whose elements are small arrays of 150 ints kept inline until they grow.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void FreeMemory_1402A4020(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

typedef void* (*AllocateFn_1402A4020)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1402A4020 { void* pSlot0; AllocateFn_1402A4020 pfnAllocate; };

typedef unsigned int Element_140208280;
struct Array_140208280
{
    Element_140208280* pData;               // 0x00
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
void sub_0000000140208280(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280

struct SmallArray_1402A4020
{
    Array_140208280 tArray;                 // 0x00
    Element_140208280 aInline[150];         // 0x18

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
            FreeMemory_1402A4020(tArray.pData);
            tArray.pData = nullptr;
        }
    }
};

struct Array_1402A4020
{
    SmallArray_1402A4020* pData;            // 0x00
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

// 0x00000001402A4020
void sub_00000001402A4020(Array_1402A4020* pThis, unsigned long long nNewSize)
{
    if (nNewSize < pThis->nSize)
    {
        SmallArray_1402A4020* pLast = pThis->pData + pThis->nSize;
        SmallArray_1402A4020* pFirst = pThis->pData + nNewSize;
        if (pFirst != pLast)
        {
            for (SmallArray_1402A4020* p = pFirst; p != pLast; ++p)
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

            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            AllocateFn_1402A4020 pfnAllocate = (*(AllocatorVtbl_1402A4020**)pAllocator)->pfnAllocate;
            SmallArray_1402A4020* pNew = (SmallArray_1402A4020*)pfnAllocate(pAllocator, nCapacity * sizeof(SmallArray_1402A4020), 16);

            SmallArray_1402A4020* pDest = pNew;
            for (SmallArray_1402A4020* p = pThis->pData, *pEnd = pThis->pData + pThis->nSize; p != pEnd; ++p, ++pDest)
            {
                pDest->Construct();
                sub_0000000140208280(&pDest->tArray, &p->tArray);
            }

            for (SmallArray_1402A4020* p = pThis->pData, *pEnd = pThis->pData + pThis->nSize; p != pEnd; ++p)
            {
                p->Destroy();
            }

            if (!pThis->bNotOwned)
            {
                FreeMemory_1402A4020(pThis->pData);
            }
            pThis->pData = pNew;
            pThis->bNotOwned = 0;
        }

        for (SmallArray_1402A4020* p = pThis->pData + pThis->nSize, *pEnd = pThis->pData + nNewSize; p != pEnd; ++p)
        {
            p->Construct();
        }
        pThis->nSize = nNewSize;
    }
}
