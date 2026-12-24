extern "C" int memcmp(const void* a, const void* b, unsigned long long n);   // 0x00000001414E2DA0
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Name_140759A10
{
    const char* pData;              // 0x00
    unsigned long long nLength;     // 0x08

    int Compare(const Name_140759A10& tOther) const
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

struct Object_140759A10
{
    char aUnknown00[0x20];
    Name_140759A10 tName;           // 0x20
};

struct PointerArray_140759A10
{
    Object_140759A10** pData;       // 0x00
    unsigned long long nCount;      // 0x08

    Object_140759A10** begin() { return pData; }
    Object_140759A10** end() { return pData + nCount; }

    void Erase(Object_140759A10** pFirst, Object_140759A10** pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nBytes = (unsigned long long)((pData + nCount) - pLast) * sizeof(Object_140759A10*);
            memcpy(pFirst, pLast, nBytes);
            nCount = (pFirst + nBytes / sizeof(Object_140759A10*)) - pData;
        }
    }
};

struct SameName_140759A10
{
    Object_140759A10* const& pKey;

    bool operator()(const Object_140759A10* pObject) const { return pObject->tName.Compare(pKey->tName) == 0; }
};

template <class It, class Pred>
inline It RemoveIf_140759A10(It pFirst, It pLast, Pred tPred)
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
// 0x0000000140759A10
unsigned long long sub_0000000140759A10(PointerArray_140759A10* pArray, Object_140759A10* const& pKey)
{
    SameName_140759A10 tPred = { pKey };
    Object_140759A10** pNewEnd = RemoveIf_140759A10(pArray->begin(), pArray->end(), tPred);
    unsigned long long nRemoved = pArray->end() - pNewEnd;
    pArray->Erase(pNewEnd, pArray->end());
    return nRemoved;
}
