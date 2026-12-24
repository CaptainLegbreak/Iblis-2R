struct Output_140F7F010
{
    float* pData;                   // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

struct Indices_140F7F010
{
    const unsigned int* pData;      // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

struct Table_140F7F010
{
    char aUnknown00[0x38];
    const float* pValues;           // 0x38
};

struct Lookup_140F7F010
{
    char aUnknown00[0x10];
    const Table_140F7F010* pTable;  // 0x10
    Indices_140F7F010 tIndices;     // 0x18
    int nConstant;                  // 0x28: the one index, or negative to use the list
};

struct Source_140F7F010
{
    void* pUnknown00;
    const Lookup_140F7F010* pLookup;   // 0x08
};

void sub_0000000140794420(float* pTo, unsigned int nValue, int nSize);   // 0x0000000140794420
// iblis: differs this unit's own view of the types; same registers and sizes

// Gathers the value at each index into the output; a constant index fills it with one value.
// 0x0000000140F7F010
void sub_0000000140F7F010(Output_140F7F010* pOutput, const Source_140F7F010* pSource)
{
    const Lookup_140F7F010* pLookup = pSource->pLookup;
    const float* pValues = pLookup->pTable->pValues;
    int nConstant = pLookup->nConstant;
    if (nConstant >= 0)
    {
        sub_0000000140794420(pOutput->pData, ((const unsigned int*)pValues)[(unsigned int)nConstant], pOutput->nStride);
        return;
    }
    Indices_140F7F010 tIndices = pLookup->tIndices;
    float* pOut = pOutput->pData;
    unsigned int nSize = pOutput->nCount ? pOutput->nCount * pOutput->nStride : 4;
    float* pEnd = (float*)((char*)pOut + nSize);
    const unsigned int* pIndex = tIndices.pData;
    for (; pOut < pEnd; ++pOut)
        *pOut = pValues[*pIndex++];
}
