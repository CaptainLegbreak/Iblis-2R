union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Slice_140F62360
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;

    Slice_140F62360() : pData(nullptr), nCount(0), nStride(0) {}
    Slice_140F62360(char* pInData, unsigned int nInCount, unsigned int nInStride) : pData(pInData), nCount(nInCount), nStride(nInStride) {}
    Slice_140F62360(const Slice_140F62360& tOther) = default;
    __forceinline void Assign(const Slice_140F62360& tOther)
    {
        _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&tOther));
    }
};

struct Entry_140F62360
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
    void* pUnused;
};

struct Base_140F62360
{
    char aPad[0x28];
    Entry_140F62360* pEntries;
};

struct Table_140F62360
{
    Base_140F62360* pBase;
    unsigned int nElemSize;
    unsigned int nCount;
};

extern int g_0000000141D38140;   // 0x0000000141D38140

static inline Slice_140F62360 GetEntry_140F62360(Base_140F62360* pBase, unsigned int nIndex)
{
    Entry_140F62360* pEntry = &pBase->pEntries[nIndex];
    char* pData = pEntry->pData;
    if (pData)
    {
        // read before the count, as the original does
        unsigned int nStride = *(volatile unsigned int*)&pEntry->nStride;
        unsigned int nCount = pEntry->nCount;
        if (nCount)
            return Slice_140F62360(pData, nCount, nStride);
    }
    return Slice_140F62360();
}

static inline Slice_140F62360 Offset_140F62360(const Slice_140F62360& tSlice, const Table_140F62360* pTable)
{
    if (tSlice.pData && tSlice.nCount)
        return Slice_140F62360(tSlice.pData + tSlice.nStride * pTable->nElemSize, pTable->nCount, tSlice.nStride);
    return tSlice;
}

// 0x0000000140F62360
Slice_140F62360* sub_0000000140F62360(Table_140F62360* pTable, Slice_140F62360* pOut, unsigned int nIndex)
{
    *pOut = Slice_140F62360();
    if (!pTable->pBase || nIndex == (unsigned int)g_0000000141D38140 || !pTable->nCount)
        return pOut;
    pOut->Assign(GetEntry_140F62360(pTable->pBase, nIndex));
    if (pOut->pData && pOut->nCount)
        pOut->Assign(Slice_140F62360(pOut->pData + pOut->nStride * pTable->nElemSize, pTable->nCount, pOut->nStride));
    return pOut;
}
