extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

template <typename T>
struct Strided_140EABD20
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline T& operator[](unsigned int i) const { return *(T*)((unsigned long long)pData + i * nStride); }
    __forceinline unsigned int CoveredBytes() const { return nStride != 0 ? nCount * nStride : (unsigned int)sizeof(T); }
};
struct Index_140EABD20
{
    unsigned short nList;                   // 0x00
    unsigned short nItem;                   // 0x02
};
typedef Strided_140EABD20<const float> List_140EABD20;
struct Lists_140EABD20
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline float Get(const Index_140EABD20& t) const
    {
        const List_140EABD20* pList = (const List_140EABD20*)(pData + t.nList * nStride);
        return *(const float*)((const char*)pList->pData + t.nItem * pList->nStride);
    }
};

// Reads one value per index out of a list of streams and writes each four times.
// 0x0000000140EABD20
void sub_0000000140EABD20(void* pThis, const Strided_140EABD20<float>* pOut, const Strided_140EABD20<const Index_140EABD20>* pIndices, const Lists_140EABD20* pLists)
{
    const unsigned int nOutStride = pOut->nStride;
    float* pDest = pOut->pData;
    const unsigned int nStride = pIndices->nStride;
    const unsigned int nCount = pIndices->nCount;
    const Index_140EABD20* pIndex = pIndices->pData;
    const Index_140EABD20* pEnd = (const Index_140EABD20*)((const char*)pIndex + pIndices->CoveredBytes());
    if (nOutStride == sizeof(float))
    {
        unsigned int iIndex = 0;
        while (pIndex < pEnd)
        {
            float aValues[128];
            unsigned int nValues = nCount - iIndex;
            if (nValues > 128)
                nValues = 128;
            for (unsigned int i = 0; i < nValues; i += 4)
            {
                const float fValue = pLists->Get(*pIndex);
                pIndex = (const Index_140EABD20*)((const char*)pIndex + nStride);
                aValues[i] = fValue;
                aValues[i + 1] = fValue;
                aValues[i + 2] = fValue;
                aValues[i + 3] = fValue;
                ++iIndex;
            }
            memcpy(pDest, aValues, nValues * sizeof(float));
        }
    }
    else
    {
        for (; pIndex < pEnd; pIndex = (const Index_140EABD20*)((const char*)pIndex + nStride))
        {
            const float fValue = pLists->Get(*pIndex);
            *pDest = fValue;
            *(float*)((char*)pDest + nOutStride) = fValue;
            *(float*)((char*)pDest + nOutStride * 2) = fValue;
            *(float*)((char*)pDest + nOutStride * 3) = fValue;
        }
    }
}
