struct Slice_140984890
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

struct Attribute_140984380
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    int nKey;                               // 0x14
};

struct Base_140984380
{
    char aPad[0x28];
    Attribute_140984380* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30
};

struct Table_140984890;
Slice_140984890* sub_0000000140984890(Table_140984890* pTable, Slice_140984890* pOut, unsigned int nIndex);   // 0x0000000140984890

struct Mesh_140984380
{
    char aPad[0xA8];
    Table_140984890* pTable;                // 0xA8
};

struct Pair_140984380
{
    int nFirst;
    int nSecond;
};

struct Span_140984380
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000141E53590;   // 0x0000000141E53590
extern char* g_00000001419ADDE0;   // 0x00000001419ADDE0
void sub_0000000140984BC0(void* pLookup, int* pSecond, int* pFirst, int nValue, unsigned char nFlag);   // 0x0000000140984BC0

inline unsigned int FindAttribute_140984380(Table_140984890* pTable, int nKey)
{
    if (nKey)
    {
        Base_140984380* pBase = *(Base_140984380**)pTable;
        for (unsigned int i = 0; i < pBase->nAttributes; ++i)
        {
            if (nKey == pBase->pAttributes[i].nKey)
                return i;
        }
    }
    return g_0000000141D38140;
}

// For each output element, reads the mesh's keyed attribute value and resolves it (with the element's flag) into a pair
// of ids.
// 0x0000000140984380
void sub_0000000140984380(Span_140984380* pOut, Span_140984380* pFlags, Mesh_140984380* pMesh)
{
    char* pLookup = g_00000001419ADDE0;
    Table_140984890* pTable = pMesh->pTable;
    Slice_140984890 tValues;
    sub_0000000140984890(pTable, &tValues, FindAttribute_140984380(pTable, g_0000000141E53590));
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
            sub_0000000140984BC0(pLookup + 0x11180, &nSecond, &nFirst, nValue, nFlag);
            Pair_140984380 tPair;
            tPair.nFirst = nFirst;
            tPair.nSecond = nSecond;
            *(Pair_140984380*)(pOut->pData + i * pOut->nStride) = tPair;
            ++i;
        } while (i < pOut->nCount);
    }
}
