struct Pool_140173600
{
    void* pVtbl;                            // 0x00
    unsigned int** ppBlocks;                // 0x08 (positions, 256 to a block)
    unsigned int** ppBlocksEnd;             // 0x10
    unsigned int** ppBlocksCapacity;        // 0x18
    unsigned int* pPackedBegin;             // 0x20 (packed handles)
    unsigned int* pPackedEnd;               // 0x28
    unsigned int* pPackedCapacity;          // 0x30
    char* pData;                            // 0x38 (components, in packed order)
};

struct CompA_140173600 { char data[0xD0]; };
struct CompB_140173600 { char data[0x80]; };

// The function a view calls for each entity: an optional value and a context pointer.
struct Func_140173600
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08
    void* pContext;                         // 0x10
    char _unk0x18[0x10];

    __forceinline Func_140173600(const Func_140173600& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            nValue = tOther.nValue;
        pContext = tOther.pContext;
    }
    __forceinline ~Func_140173600() { bHasValue = false; }

    void Call(unsigned int nEntity, CompA_140173600* pA, CompB_140173600* pB);   // 0x0000000140175800
};

struct View_140173600
{
    Pool_140173600* pPoolB;                 // 0x00
    Pool_140173600* pPoolA;                 // 0x08
    char _unk0x10[0x8];
    Pool_140173600* pSmallest;              // 0x18
};

// A sparse slot: the packed index in the low 20 bits (0xFFFFF: none), the version above.
struct Entity_140173600
{
    unsigned int nIndex : 20;
    unsigned int nVersion : 12;
};

__forceinline bool Contains_140173600(Pool_140173600* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pPool->ppBlocksEnd - pPool->ppBlocks))
    {
        unsigned int* pSlots = pPool->ppBlocks[nPage];
        if (pSlots && ((Entity_140173600*)pSlots)[nEntity & 0xFF].nIndex != 0xFFFFF)
            return true;
    }
    return false;
}

__forceinline unsigned int Index_140173600(Pool_140173600* pPool, unsigned int nEntity)
{
    return pPool->ppBlocks[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

__forceinline void EachA_140173600(View_140173600* pView, Func_140173600 tFunc)
{
    if (!pView->pSmallest)
        return;
    Pool_140173600* pPool = pView->pPoolA;
    for (unsigned long long n = pPool->pPackedEnd - pPool->pPackedBegin; n; --n)
    {
        unsigned int nEntity = pPool->pPackedBegin[n - 1];
        Pool_140173600* pOther = pView->pPoolB;
        if (Contains_140173600(pOther, nEntity))
            tFunc.Call(nEntity, &((CompA_140173600*)pPool->pData)[n - 1], &((CompB_140173600*)pOther->pData)[Index_140173600(pOther, nEntity)]);
    }
}

__forceinline void EachB_140173600(View_140173600* pView, Func_140173600 tFunc)
{
    if (!pView->pSmallest)
        return;
    Pool_140173600* pPool = pView->pPoolB;
    for (unsigned long long n = pPool->pPackedEnd - pPool->pPackedBegin; n; --n)
    {
        unsigned int nEntity = pPool->pPackedBegin[n - 1];
        Pool_140173600* pOther = pView->pPoolA;
        if (Contains_140173600(pOther, nEntity))
            tFunc.Call(nEntity, &((CompA_140173600*)pOther->pData)[Index_140173600(pOther, nEntity)], &((CompB_140173600*)pPool->pData)[n - 1]);
    }
}

// Calls tFunc for each entity that has both components, walking the smaller of the two pools from its end.
// 0x0000000140173600
void sub_0000000140173600(View_140173600* pView, Func_140173600 tFunc)
{
    if (pView->pPoolA == pView->pSmallest)
        EachA_140173600(pView, tFunc);
    if (pView->pPoolB == pView->pSmallest)
        EachB_140173600(pView, tFunc);
}
