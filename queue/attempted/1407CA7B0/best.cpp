extern "C" int memcmp(const void* a, const void* b, unsigned long long n);   // 0x00000001415713E0
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Name_1407CA7B0
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08

    int Compare(const Name_1407CA7B0& tOther) const
    {
        unsigned long long n = tOther.nLength < nLength ? tOther.nLength : nLength;
        if (n)
        {
            int nResult = memcmp(pData, tOther.pData, n);
            if (nResult)
                return nResult;
        }
        return (int)(nLength - tOther.nLength);
    }
};

struct Object_1407CA7B0
{
    char aUnknown00[0x20];
    Name_1407CA7B0 tName;           // 0x20
};

struct PointerArray_1407CA7B0
{
    Object_1407CA7B0** pData;       // 0x00
    unsigned long long nCount;      // 0x08

    Object_1407CA7B0** begin() { return pData; }
    Object_1407CA7B0** end() { return pData + nCount; }

    void Erase(Object_1407CA7B0** pFirst, Object_1407CA7B0** pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nBytes = (unsigned long long)((pData + nCount) - pLast) * sizeof(Object_1407CA7B0*);
            memcpy(pFirst, pLast, nBytes);
            nCount = (pFirst + nBytes / sizeof(Object_1407CA7B0*)) - pData;
        }
    }
};

struct SameName_1407CA7B0
{
    Object_1407CA7B0* const& pKey;

    bool operator()(const Object_1407CA7B0* pObject) const { return pObject->tName.Compare(pKey->tName) == 0; }
};

template <class It, class Pred>
inline It RemoveIf_1407CA7B0(It pFirst, It pLast, Pred tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    It pNext = pFirst;
    if (pFirst != pLast)
    {
        while (++pNext != pLast)
        {
            if (!tPred(*pNext))
            {
                *pFirst = *pNext;
                ++pFirst;
            }
        }
    }
    return pFirst;
}

// Removes every object whose name equals the key's name; returns how many were removed.
// 0x00000001407CA7B0
unsigned long long sub_00000001407CA7B0(PointerArray_1407CA7B0* pArray, Object_1407CA7B0* const& pKey)
{
    SameName_1407CA7B0 tPred = { pKey };
    Object_1407CA7B0** pNewEnd = RemoveIf_1407CA7B0(pArray->begin(), pArray->end(), tPred);
    unsigned long long nRemoved = pArray->end() - pNewEnd;
    pArray->Erase(pNewEnd, pArray->end());
    return nRemoved;
}
