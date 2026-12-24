struct Slice_140911CF0
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

struct Attribute_1409117E0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    int nKey;                               // 0x14
};

struct Base_1409117E0
{
    char aPad[0x28];
    Attribute_1409117E0* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30
};

struct Table_140911CF0;
Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, unsigned int nIndex);   // 0x0000000140911CF0

struct Mesh_1409117E0
{
    char aPad[0xA8];
    Table_140911CF0* pTable;                // 0xA8
};

struct Pair_1409117E0
{
    int nFirst;
    int nSecond;
};

struct Span_1409117E0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_0000000141D642E0;   // 0x0000000141D642E0
extern char* g_00000001418BE870;   // 0x00000001418BE870
void sub_0000000140912020(void* pLookup, int* pSecond, int* pFirst, int nValue, unsigned char nFlag);   // 0x0000000140912020

inline unsigned int FindAttribute_1409117E0(Table_140911CF0* pTable, int nKey)
{
    if (nKey)
    {
        Base_1409117E0* pBase = *(Base_1409117E0**)pTable;
        for (unsigned int i = 0; i < pBase->nAttributes; ++i)
        {
            if (nKey == pBase->pAttributes[i].nKey)
                return i;
        }
    }
    return g_0000000141C48F60;
}

// For each output element, reads the mesh's keyed attribute value and resolves it (with the element's flag) into a pair
// of ids.
// 0x00000001409117E0
void sub_00000001409117E0(Span_1409117E0* pOut, Span_1409117E0* pFlags, Mesh_1409117E0* pMesh)
{
    char* pLookup = g_00000001418BE870;
    Table_140911CF0* pTable = pMesh->pTable;
    Slice_140911CF0 tValues;
    sub_0000000140911CF0(pTable, &tValues, FindAttribute_1409117E0(pTable, g_0000000141D642E0));
    unsigned int i = 0;
    if (i < pOut->nCount)
    {
        unsigned int nValueStride = tValues.nStride;
        char* pValues = tValues.pData;
        do
        {
            int nSecond = -1;
            int nFirst = -1;
            int nValue = *(int*)(pValues + i * nValueStride);
            unsigned char nFlag = pFlags->nCount > 0 ? pFlags->pData[i * pFlags->nStride] : 0;
            sub_0000000140912020(pLookup + 0x11180, &nSecond, &nFirst, nValue, nFlag);
            Pair_1409117E0 tPair;
            tPair.nFirst = nFirst;
            tPair.nSecond = nSecond;
            *(Pair_1409117E0*)(pOut->pData + i * pOut->nStride) = tPair;
            ++i;
        } while (i < pOut->nCount);
    }
}
