struct StridedArray_141023910
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Source_14101EBD0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    unsigned int* pValues;                  // 0x10
    unsigned int nValues;                   // 0x18
};

struct Tag_14101EBD0
{
};

void sub_0000000141023EB0(StridedArray_141023910* pArray);   // 0x0000000141023EB0
bool sub_0000000141028050(StridedArray_141023910* pOut, Source_14101EBD0* pSource, void* a3, void* a4, void* a5, Tag_14101EBD0 t1, Tag_14101EBD0 t2, unsigned int nValue);   // 0x0000000141028050

// 0x000000014101EBD0
void sub_000000014101EBD0(StridedArray_141023910* pOut, Source_14101EBD0* pSource, void* a3, void* a4, void* a5, unsigned int nIndex)
{
    if (pSource && pSource->pFirst && pSource->pSecond && nIndex < pSource->nValues)
    {
        if (sub_0000000141028050(pOut, pSource, a3, a4, a5, Tag_14101EBD0(), Tag_14101EBD0(), pSource->pValues[nIndex]))
            return;
    }

    sub_0000000141023EB0(pOut);
}
