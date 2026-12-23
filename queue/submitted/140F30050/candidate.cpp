extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

template <typename T>
struct Strided_140F30050
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline T& operator[](unsigned int i) const { return *(T*)((unsigned long long)pData + i * nStride); }
    __forceinline unsigned int CoveredBytes() const { return nStride != 0 ? nCount * nStride : (unsigned int)sizeof(T); }
};
struct Index_140F30050
{
    unsigned short nList;                   // 0x00
    unsigned short nItem;                   // 0x02
};
typedef Strided_140F30050<const float> List_140F30050;
struct Lists_140F30050
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline float Get(const Index_140F30050& t) const
    {
        const List_140F30050* pList = (const List_140F30050*)(pData + t.nList * nStride);
        return *(const float*)((const char*)pList->pData + t.nItem * pList->nStride);
    }
};

// Reads one value per index out of a list of streams and writes each four times.
// 0x0000000140F30050
void sub_0000000140F30050(void* pThis, const Strided_140F30050<float>* pOut, const Strided_140F30050<const Index_140F30050>* pIndices, const Lists_140F30050* pLists)
{
    const unsigned int nOutStride = pOut->nStride;
    float* pDest = pOut->pData;
    const unsigned int nStride = pIndices->nStride;
    const unsigned int nCount = pIndices->nCount;
    const Index_140F30050* pIndex = pIndices->pData;
    const Index_140F30050* pEnd = (const Index_140F30050*)((const char*)pIndex + pIndices->CoveredBytes());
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
                pIndex = (const Index_140F30050*)((const char*)pIndex + nStride);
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
        for (; pIndex < pEnd; pIndex = (const Index_140F30050*)((const char*)pIndex + nStride))
        {
            const float fValue = pLists->Get(*pIndex);
            *pDest = fValue;
            *(float*)((char*)pDest + nOutStride) = fValue;
            *(float*)((char*)pDest + nOutStride * 2) = fValue;
            *(float*)((char*)pDest + nOutStride * 3) = fValue;
        }
    }
}
