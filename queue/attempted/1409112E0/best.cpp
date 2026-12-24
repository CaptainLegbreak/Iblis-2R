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
    unsigned int nEntries;                  // 0x30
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

Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, unsigned int nIndex);   // 0x0000000140911CF0

struct Attribute_1409112E0
{
    char aPad[0x14];
    int nId;                                // 0x14
};
struct Pair_1409112E0
{
    int nFirst;
    int nSecond;
};
struct Output_1409112E0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Mesh_1409112E0
{
    char aPad[0xA8];
    Table_140911CF0* pTable;                // 0xA8
};
struct Lookup_1409112E0;
void sub_00000001409122D0(Lookup_1409112E0* pLookup, int* pSecond, int* pFirst, int nKey, bool bFlag);   // 0x00000001409122D0
extern char* g_00000001418BE870;   // 0x00000001418BE870
extern int g_0000000141D642E0;   // 0x0000000141D642E0

inline unsigned int FindAttribute_1409112E0(Base_140911CF0* pBase, int nId)
{
    if (nId)
    {
        Attribute_1409112E0* pAttributes = (Attribute_1409112E0*)pBase->pEntries;
        for (unsigned int i = 0; i < pBase->nEntries; ++i)
        {
            if (nId == pAttributes[i].nId)
                return i;
        }
    }
    return g_0000000141C48F60;
}

// Fills the output with one pair per element: each element's key, read from the mesh's attribute with the current id,
// is looked up and the two values found (or -1) are stored.
// 0x00000001409112E0
void sub_00000001409112E0(Output_1409112E0* pOut, Mesh_1409112E0* pMesh)
{
    char* pContext = g_00000001418BE870;
    Table_140911CF0* pTable = pMesh->pTable;
    struct { char* pData; unsigned int nCount; unsigned int nStride; } tKeys;
    sub_0000000140911CF0(pTable, (Slice_140911CF0*)&tKeys, FindAttribute_1409112E0(pTable->pBase, g_0000000141D642E0));
    unsigned int i = 0;
    if (pOut->nCount)
    {
        char* pKeys = tKeys.pData;
        const unsigned int nKeyStride = tKeys.nStride;
        do
        {
            int nSecond = -1;
            int nFirst = -1;
            sub_00000001409122D0((Lookup_1409112E0*)(pContext + 0xC0), &nSecond, &nFirst, *(int*)(pKeys + i * nKeyStride), false);
            *(Pair_1409112E0*)(pOut->pData + i * pOut->nStride) = { nFirst, nSecond };
            ++i;
        } while (i < pOut->nCount);
    }
}
