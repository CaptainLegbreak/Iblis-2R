struct Output_1410032E0
{
    float* pData;                   // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

struct Indices_1410032E0
{
    const unsigned int* pData;      // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

struct Table_1410032E0
{
    char aUnknown00[0x38];
    const float* pValues;           // 0x38
};

struct Lookup_1410032E0
{
    char aUnknown00[0x10];
    const Table_1410032E0* pTable;  // 0x10
    Indices_1410032E0 tIndices;     // 0x18
    int nConstant;                  // 0x28: the one index, or negative to use the list
};

struct Source_1410032E0
{
    void* pUnknown00;
    const Lookup_1410032E0* pLookup;   // 0x08
};

void sub_0000000140805540(float* pTo, unsigned int nValue, int nSize);   // 0x0000000140805540
// iblis: differs this unit's own view of the types; same registers and sizes

// Gathers the value at each index into the output; a constant index fills it with one value.
// 0x00000001410032E0
void sub_00000001410032E0(Output_1410032E0* pOutput, const Source_1410032E0* pSource)
{
    const Lookup_1410032E0* pLookup = pSource->pLookup;
    const float* pValues = pLookup->pTable->pValues;
    int nConstant = pLookup->nConstant;
    if (nConstant >= 0)
    {
        sub_0000000140805540(pOutput->pData, ((const unsigned int*)pValues)[(unsigned int)nConstant], pOutput->nStride);
        return;
    }
    Indices_1410032E0 tIndices = pLookup->tIndices;
    float* pOut = pOutput->pData;
    unsigned int nSize = pOutput->nCount ? pOutput->nCount * pOutput->nStride : 4;
    float* pEnd = (float*)((char*)pOut + nSize);
    const unsigned int* pIndex = tIndices.pData;
    for (; pOut < pEnd; ++pOut)
        *pOut = pValues[*pIndex++];
}
