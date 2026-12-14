struct Array_141024310;
void sub_0000000141024310(Array_141024310* pArray);   // 0x0000000141024310

struct Source_1410224C0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    int* pValues;                           // 0x10
    unsigned int nValues;                   // 0x18
};

bool sub_0000000141029D00(Array_141024310* pOut, const Source_1410224C0* pSource, void* pArg3, void* pArg4, void* pArg5,
                          int nValue, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029D00

// Fills pOut from the source's entry nIndex; clears pOut when the source is missing, the index is out of range or the
// fill fails.
// 0x00000001410224C0
void sub_00000001410224C0(Array_141024310* pOut, const Source_1410224C0* pSource, void* pArg3, void* pArg4, void* pArg5,
                          unsigned int nIndex, void* pArg7, void* pArg8)
{
    if (pSource && pSource->pFirst && pSource->pSecond && nIndex < pSource->nValues)
    {
        if (sub_0000000141029D00(pOut, pSource, pArg3, pArg4, pArg5, pSource->pValues[nIndex], pArg7, pArg8, true))
            return;
    }
    sub_0000000141024310(pOut);
}
