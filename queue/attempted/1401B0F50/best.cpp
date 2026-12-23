struct Pool_1401B0F50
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

struct CompA_1401B0F50 { char data[0xD0]; };
struct CompB_1401B0F50 { char data[0x80]; };

// The function a view calls for each entity: an optional value and a context pointer.
struct Func_1401B0F50
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08
    void* pContext;                         // 0x10
    char _unk0x18[0x10];

    __forceinline Func_1401B0F50(const Func_1401B0F50& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            nValue = tOther.nValue;
        pContext = tOther.pContext;
    }
    __forceinline ~Func_1401B0F50() { bHasValue = false; }

    void Call(unsigned int nEntity, CompA_1401B0F50* pA, CompB_1401B0F50* pB);   // 0x00000001401B3150
};

struct View_1401B0F50
{
    Pool_1401B0F50* pPoolB;                 // 0x00
    Pool_1401B0F50* pPoolA;                 // 0x08
    char _unk0x10[0x8];
    Pool_1401B0F50* pSmallest;              // 0x18
};

// A sparse slot: the packed index in the low 20 bits (0xFFFFF: none), the version above.
struct Entity_1401B0F50
{
    unsigned int nIndex : 20;
    unsigned int nVersion : 12;
};

__forceinline bool Contains_1401B0F50(Pool_1401B0F50* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pPool->ppBlocksEnd - pPool->ppBlocks))
    {
        unsigned int* pSlots = pPool->ppBlocks[nPage];
        if (pSlots && ((Entity_1401B0F50*)pSlots)[nEntity & 0xFF].nIndex != 0xFFFFF)
            return true;
    }
    return false;
}

__forceinline unsigned int Index_1401B0F50(Pool_1401B0F50* pPool, unsigned int nEntity)
{
    return pPool->ppBlocks[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}

__forceinline void EachA_1401B0F50(View_1401B0F50* pView, Func_1401B0F50 tFunc)
{
    if (!pView->pSmallest)
        return;
    Pool_1401B0F50* pPool = pView->pPoolA;
    for (unsigned long long n = pPool->pPackedEnd - pPool->pPackedBegin; n; --n)
    {
        unsigned int nEntity = pPool->pPackedBegin[n - 1];
        Pool_1401B0F50* pOther = pView->pPoolB;
        if (Contains_1401B0F50(pOther, nEntity))
            tFunc.Call(nEntity, &((CompA_1401B0F50*)pPool->pData)[n - 1], &((CompB_1401B0F50*)pOther->pData)[Index_1401B0F50(pOther, nEntity)]);
    }
}

__forceinline void EachB_1401B0F50(View_1401B0F50* pView, Func_1401B0F50 tFunc)
{
    if (!pView->pSmallest)
        return;
    Pool_1401B0F50* pPool = pView->pPoolB;
    for (unsigned long long n = pPool->pPackedEnd - pPool->pPackedBegin; n; --n)
    {
        unsigned int nEntity = pPool->pPackedBegin[n - 1];
        Pool_1401B0F50* pOther = pView->pPoolA;
        if (Contains_1401B0F50(pOther, nEntity))
            tFunc.Call(nEntity, &((CompA_1401B0F50*)pOther->pData)[Index_1401B0F50(pOther, nEntity)], &((CompB_1401B0F50*)pPool->pData)[n - 1]);
    }
}

// Calls tFunc for each entity that has both components, walking the smaller of the two pools from its end.
// 0x00000001401B0F50
void sub_00000001401B0F50(View_1401B0F50* pView, Func_1401B0F50 tFunc)
{
    if (pView->pPoolA == pView->pSmallest)
        EachA_1401B0F50(pView, tFunc);
    if (pView->pPoolB == pView->pSmallest)
        EachB_1401B0F50(pView, tFunc);
}
