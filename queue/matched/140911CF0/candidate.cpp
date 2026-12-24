union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Slice_140911CF0
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;

    Slice_140911CF0() : pData(nullptr), nCount(0), nStride(0) {}
    Slice_140911CF0(char* pInData, unsigned int nInCount, unsigned int nInStride) : pData(pInData), nCount(nInCount), nStride(nInStride) {}
    Slice_140911CF0(const Slice_140911CF0& tOther) = default;
    __forceinline void Assign(const Slice_140911CF0& tOther)
    {
        _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&tOther));
    }
};

struct Entry_140911CF0
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
    void* pUnused;
};

struct Base_140911CF0
{
    char aPad[0x28];
    Entry_140911CF0* pEntries;
};

struct Table_140911CF0
{
    Base_140911CF0* pBase;
    unsigned int nElemSize;
    unsigned int nCount;
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60

static inline Slice_140911CF0 GetEntry_140911CF0(Base_140911CF0* pBase, unsigned int nIndex)
{
    Entry_140911CF0* pEntry = &pBase->pEntries[nIndex];
    if (pEntry->pData && pEntry->nStride - 1 > 2 && pEntry->nCount)
        return Slice_140911CF0(pEntry->pData, pEntry->nCount, pEntry->nStride);
    return Slice_140911CF0();
}

static inline Slice_140911CF0 Offset_140911CF0(const Slice_140911CF0& tSlice, const Table_140911CF0* pTable)
{
    if (tSlice.pData && tSlice.nCount)
        return Slice_140911CF0(tSlice.pData + tSlice.nStride * pTable->nElemSize, pTable->nCount, tSlice.nStride);
    return tSlice;
}

// 0x0000000140911CF0
Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, unsigned int nIndex)
{
    *pOut = Slice_140911CF0();
    if (!pTable->pBase || nIndex == (unsigned int)g_0000000141C48F60 || !pTable->nCount)
        return pOut;
    pOut->Assign(GetEntry_140911CF0(pTable->pBase, nIndex));
    if (pOut->pData && pOut->nCount)
        pOut->Assign(Slice_140911CF0(pOut->pData + pOut->nStride * pTable->nElemSize, pTable->nCount, pOut->nStride));
    return pOut;
}
