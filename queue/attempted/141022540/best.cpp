struct Array_141024780;
void sub_0000000141024780(Array_141024780* pArray);   // 0x0000000141024780

struct Source_141022540
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    int* pValues;                           // 0x10
    unsigned int nValues;                   // 0x18
};

bool sub_0000000141029F80(Array_141024780* pOut, const Source_141022540* pSource, void* pArg3, void* pArg4, void* pArg5,
                          int nValue, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029F80

// Fills pOut from the source's entry nIndex; clears pOut when the source is missing, the index is out of range or the
// fill fails.
// 0x0000000141022540
void sub_0000000141022540(Array_141024780* pOut, const Source_141022540* pSource, void* pArg3, void* pArg4, void* pArg5,
                          unsigned int nIndex, void* pArg7, void* pArg8)
{
    if (pSource && pSource->pFirst && pSource->pSecond && nIndex < pSource->nValues)
    {
        if (sub_0000000141029F80(pOut, pSource, pArg3, pArg4, pArg5, pSource->pValues[nIndex], pArg7, pArg8, true))
            return;
    }
    sub_0000000141024780(pOut);
}
