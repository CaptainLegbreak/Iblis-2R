union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Slice_140984890
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;

    Slice_140984890() : pData(nullptr), nCount(0), nStride(0) {}
    Slice_140984890(char* pInData, unsigned int nInCount, unsigned int nInStride) : pData(pInData), nCount(nInCount), nStride(nInStride) {}
    Slice_140984890(const Slice_140984890& tOther) = default;
    __forceinline void Assign(const Slice_140984890& tOther)
    {
        _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&tOther));
    }
};

struct Entry_140984890
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
    void* pUnused;
};

struct Base_140984890
{
    char aPad[0x28];
    Entry_140984890* pEntries;
    unsigned int nEntries;                  // 0x30
};

struct Table_140984890
{
    Base_140984890* pBase;
    unsigned int nElemSize;
    unsigned int nCount;
};

extern int g_0000000141D38140;   // 0x0000000141D38140

static inline Slice_140984890 GetEntry_140984890(Base_140984890* pBase, unsigned int nIndex)
{
    Entry_140984890* pEntry = &pBase->pEntries[nIndex];
    if (pEntry->pData && pEntry->nStride - 1 > 2 && pEntry->nCount)
        return Slice_140984890(pEntry->pData, pEntry->nCount, pEntry->nStride);
    return Slice_140984890();
}

static inline Slice_140984890 Offset_140984890(const Slice_140984890& tSlice, const Table_140984890* pTable)
{
    if (tSlice.pData && tSlice.nCount)
        return Slice_140984890(tSlice.pData + tSlice.nStride * pTable->nElemSize, pTable->nCount, tSlice.nStride);
    return tSlice;
}

Slice_140984890* sub_0000000140984890(Table_140984890* pTable, Slice_140984890* pOut, unsigned int nIndex);   // 0x0000000140984890

struct Attribute_140983E80
{
    char aPad[0x14];
    int nId;                                // 0x14
};
struct Pair_140983E80
{
    int nFirst;
    int nSecond;
};
struct Output_140983E80
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Mesh_140983E80
{
    char aPad[0xA8];
    Table_140984890* pTable;                // 0xA8
};
struct Lookup_140983E80;
void sub_0000000140984E70(Lookup_140983E80* pLookup, int* pSecond, int* pFirst, int nKey, bool bFlag);   // 0x0000000140984E70
extern char* g_00000001419ADDE0;   // 0x00000001419ADDE0
extern int g_0000000141E53590;   // 0x0000000141E53590

inline unsigned int FindAttribute_140983E80(Base_140984890* pBase, int nId)
{
    if (nId)
    {
        Attribute_140983E80* pAttributes = (Attribute_140983E80*)pBase->pEntries;
        for (unsigned int i = 0; i < pBase->nEntries; ++i)
        {
            if (nId == pAttributes[i].nId)
                return i;
        }
    }
    return g_0000000141D38140;
}

// Fills the output with one pair per element: each element's key, read from the mesh's attribute with the current id,
// is looked up and the two values found (or -1) are stored.
// 0x0000000140983E80
void sub_0000000140983E80(Output_140983E80* pOut, Mesh_140983E80* pMesh)
{
    char* pContext = g_00000001419ADDE0;
    Table_140984890* pTable = pMesh->pTable;
    struct { char* pData; unsigned int nCount; unsigned int nStride; } tKeys;
    sub_0000000140984890(pTable, (Slice_140984890*)&tKeys, FindAttribute_140983E80(pTable->pBase, g_0000000141E53590));
    unsigned int i = 0;
    if (pOut->nCount)
    {
        char* pKeys = tKeys.pData;
        const unsigned int nKeyStride = tKeys.nStride;
        do
        {
            int nSecond = -1;
            int nFirst = -1;
            sub_0000000140984E70((Lookup_140983E80*)(pContext + 0xC0), &nSecond, &nFirst, *(int*)(pKeys + i * nKeyStride), false);
            *(Pair_140983E80*)(pOut->pData + i * pOut->nStride) = { nFirst, nSecond };
            ++i;
        } while (i < pOut->nCount);
    }
}
