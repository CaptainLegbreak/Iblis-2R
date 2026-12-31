// A flat map kept sorted by its 64-bit key (24-byte entries: the key and a shared reference): finds the entry for a key
// by binary search, or makes an empty one in its place (appended, or in a hole that 0x1404C67F0 opens), and returns it.
#include <new>

struct RefCount_1404C57F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();    // +0x10
    virtual void DeleteThis(); // +0x18
    long nUses;                // +0x08
    long nWeaks;               // +0x0C
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// Steps the count down and gives what is left.
inline int Decrement(long volatile* pCount)
{
    const int& nBefore = _InterlockedExchangeAdd(pCount, -1);
    return nBefore - 1;
}

inline void Release_1404C57F0(RefCount_1404C57F0* pRep)
{
    if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (Decrement(&pRep->nWeaks) == 0)
            pRep->DeleteThis();
    }
}

struct Element_1404C57F0
{
    unsigned long long nKey;  // 0x00
    void* pObject;            // 0x08
    RefCount_1404C57F0* pRep; // 0x10

    Element_1404C57F0() : nKey(0), pObject(nullptr), pRep(nullptr)
    {
    }
    Element_1404C57F0& operator=(Element_1404C57F0&& tOther)
    {
        RefCount_1404C57F0* pOld = pRep;
        nKey = tOther.nKey;
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.nKey = 0;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
        if (pOld)
            Release_1404C57F0(pOld);
        return *this;
    }
};

struct Hole_1404C57F0
{
    Element_1404C57F0* pFirst;
    Element_1404C57F0* pLast;
    unsigned long long nUnused;
};

struct Array_1404C6780
{
    Element_1404C57F0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;

    Hole_1404C57F0 sub_00000001404C67F0(Element_1404C57F0* pWhere); // 0x00000001404C67F0
};

void sub_00000001404C5D00(Array_1404C6780* p, unsigned long long nRequired); // 0x00000001404C5D00

inline Element_1404C57F0* LowerBound_1404C57F0(Element_1404C57F0* pLow, Element_1404C57F0* pHigh, const unsigned long long& nKey)
{
    while (pLow != pHigh)
    {
        Element_1404C57F0* pMid = pLow + (pHigh - pLow) / 2;
        if (pMid->nKey < nKey)
            pLow = pMid + 1;
        else
            pHigh = pMid;
    }
    return pLow;
}

// 0x00000001404C57F0
Element_1404C57F0* sub_00000001404C57F0(Array_1404C6780* p, const unsigned long long& nKey)
{
    Element_1404C57F0* const& pBegin = p->pData;
    Element_1404C57F0* const& pEnd = pBegin + p->nSize;
    Element_1404C57F0* const& pFound = LowerBound_1404C57F0(pBegin, pEnd, nKey);
    if (pFound == pEnd)
    {
        if (p->nSize == p->nCapacity)
            sub_00000001404C5D00(p, p->nCapacity + 1);
        Element_1404C57F0* const& pNew = new (p->pData + p->nSize) Element_1404C57F0();
        ++p->nSize;
        return pNew;
    }
    if (!(nKey < pFound->nKey))
        return pFound;
    const long long nIndex = pFound - pBegin;
    Hole_1404C57F0 tHole = p->sub_00000001404C67F0(pFound);
    if (tHole.pFirst == tHole.pLast)
        new (tHole.pLast) Element_1404C57F0();
    else
        *tHole.pFirst = Element_1404C57F0();
    return p->pData + nIndex;
}
