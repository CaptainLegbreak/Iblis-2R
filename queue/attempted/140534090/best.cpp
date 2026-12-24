// A flat map kept sorted by its 64-bit key (24-byte entries: the key and a shared reference): finds the entry for a key
// by binary search, or makes an empty one in its place (appended, or in a hole that 0x140535090 opens), and returns it.
#include <new>

struct RefCount_140534090
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // +0x10
    virtual void DeleteThis();              // +0x18
    long nUses;                             // +0x08
    long nWeaks;                            // +0x0C
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

inline void Release_140534090(RefCount_140534090* pRep)
{
    if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
}

struct Element_140534090
{
    unsigned long long nKey;                // 0x00
    void* pObject;                          // 0x08
    RefCount_140534090* pRep;               // 0x10

    Element_140534090() : nKey(0), pObject(nullptr), pRep(nullptr) {}
    Element_140534090& operator=(Element_140534090&& tOther)
    {
        RefCount_140534090* pOld = pRep;
        nKey = tOther.nKey;
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.nKey = 0;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
        if (pOld)
            Release_140534090(pOld);
        return *this;
    }
};

struct Hole_140534090
{
    Element_140534090* pFirst;
    Element_140534090* pLast;
    unsigned long long nUnused;
};

struct Array_140535020
{
    Element_140534090* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;

    Hole_140534090 sub_0000000140535090(Element_140534090* pWhere);   // 0x0000000140535090
};

void sub_00000001405345A0(Array_140535020* p, unsigned long long nRequired);   // 0x00000001405345A0

inline Element_140534090* LowerBound_140534090(Element_140534090* pLow, Element_140534090* pHigh, const unsigned long long& nKey)
{
    while (pLow != pHigh)
    {
        Element_140534090* pMid = pLow + (pHigh - pLow) / 2;
        if (pMid->nKey < nKey)
            pLow = pMid + 1;
        else
            pHigh = pMid;
    }
    return pLow;
}

// 0x0000000140534090
Element_140534090* sub_0000000140534090(Array_140535020* p, const unsigned long long& nKey)
{
    Element_140534090* pBegin = p->pData;
    Element_140534090* pEnd = pBegin + p->nSize;
    Element_140534090* pFound = LowerBound_140534090(pBegin, pEnd, nKey);
    if (pFound == pEnd)
    {
        if (p->nSize == p->nCapacity)
            sub_00000001405345A0(p, p->nCapacity + 1);
        Element_140534090* pNew = new (p->pData + p->nSize) Element_140534090();
        ++p->nSize;
        return pNew;
    }
    if (nKey < pFound->nKey)
    {
        const long long nIndex = pFound - pBegin;
        Hole_140534090 tHole = p->sub_0000000140535090(pFound);
        if (tHole.pFirst == tHole.pLast)
            new (tHole.pLast) Element_140534090();
        else
            *tHole.pFirst = Element_140534090();
        return p->pData + nIndex;
    }
    return pFound;
}
