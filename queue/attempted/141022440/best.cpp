struct Array_141023EB0;
void sub_0000000141023EB0(Array_141023EB0* pArray);   // 0x0000000141023EB0

struct Source_141022440
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    int* pValues;                           // 0x10
    unsigned int nValues;                   // 0x18
};

bool sub_0000000141029AB0(Array_141023EB0* pOut, const Source_141022440* pSource, void* pArg3, void* pArg4, void* pArg5,
                          int nValue, void* pArg7, void* pArg8, bool bFlag);   // 0x0000000141029AB0

// Fills pOut from the source's entry nIndex; clears pOut when the source is missing, the index is out of range or the
// fill fails.
// 0x0000000141022440
void sub_0000000141022440(Array_141023EB0* pOut, const Source_141022440* pSource, void* pArg3, void* pArg4, void* pArg5,
                          unsigned int nIndex, void* pArg7, void* pArg8)
{
    if (pSource && pSource->pFirst && pSource->pSecond && nIndex < pSource->nValues)
    {
        if (sub_0000000141029AB0(pOut, pSource, pArg3, pArg4, pArg5, pSource->pValues[nIndex], pArg7, pArg8, true))
            return;
    }
    sub_0000000141023EB0(pOut);
}
