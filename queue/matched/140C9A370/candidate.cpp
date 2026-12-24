// iblis: std:c++17
// 0x0000000140C9A370  Pops the heap hole at an index: moves the larger child up until the bottom is reached, then
// pushes the value back up from that hole (std::_Pop_heap_hole_by_index over 0x1E8-byte elements with a
// small-buffer callable as the comparison).

struct Element_0000000140C3DFE0
{
    char aUnknown[0x1E8];

    Element_0000000140C3DFE0& operator=(Element_0000000140C3DFE0&& tOther);   // 0x0000000140C998D0
};


union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object held in the callable: slot 0 destroys it, slot 1 compares two elements.
struct Target_140C9A370
{
    virtual void Destroy(bool bFree) = 0;
    virtual bool Compare(Element_0000000140C3DFE0&& tLeft, Element_0000000140C3DFE0&& tRight) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Less_140C9A370;
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Less_140C9A370
{
    Tagged14005F1C0 tWord;
    char aStorage[0x20];            // the rest of the in-place target

    Less_140C9A370(const Less_140C9A370& tOther)
    {
        tWord.nValue = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Less_140C9A370*>(&tOther)));
    }
    ~Less_140C9A370()
    {
        Target_140C9A370* pTarget = tWord.bHeap ? (Target_140C9A370*)(tWord.nValue & ~1ull) : (Target_140C9A370*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70(&tWord);
        }
    }
    bool operator()(Element_0000000140C3DFE0* pLeft, Element_0000000140C3DFE0* pRight)
    {
        Target_140C9A370* pTarget = tWord.bHeap ? (Target_140C9A370*)(tWord.nValue & ~1ull) : (Target_140C9A370*)this;
        return pTarget->Compare((Element_0000000140C3DFE0&&)*pLeft, (Element_0000000140C3DFE0&&)*pRight);
    }
};

inline void PushHeap_140C9A370(Element_0000000140C3DFE0* pFirst, long long nHole, long long nTop, Element_0000000140C3DFE0* pValue,
                               Less_140C9A370 tLess)
{
    for (long long nIdx = (nHole - 1) >> 1; nHole > nTop && tLess(&pFirst[nIdx], pValue); nIdx = (nHole - 1) >> 1)
    {
        pFirst[nHole] = (Element_0000000140C3DFE0&&)pFirst[nIdx];
        nHole = nIdx;
    }
    pFirst[nHole] = (Element_0000000140C3DFE0&&)*pValue;
}

// 0x0000000140C9A370
void sub_0000000140C9A370(Element_0000000140C3DFE0* pFirst, long long nHole, long long nBottom, Element_0000000140C3DFE0* pValue,
                          Less_140C9A370 tLess)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (tLess(&pFirst[nIdx], &pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = (Element_0000000140C3DFE0&&)pFirst[nIdx];
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        pFirst[nHole] = (Element_0000000140C3DFE0&&)pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }
    PushHeap_140C9A370(pFirst, nHole, nTop, pValue, tLess);
}
