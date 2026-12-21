// 0x0000000140D1CF80  Pops the heap hole at an index: moves the larger child up until the bottom is reached, then
// pushes the value back up from that hole (std::_Pop_heap_hole_by_index over 0x1E8-byte elements with a
// small-buffer callable as the comparison).

struct Element_140D1CF80
{
    char aUnknown[0x1E8];
};

void sub_0000000140D1C4E0(Element_140D1CF80* pThis, Element_140D1CF80* pOther);   // 0x0000000140D1C4E0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object held in the callable: slot 0 destroys it, slot 1 compares two elements.
struct Target_140D1CF80
{
    virtual void Destroy(bool bFree) = 0;
    virtual bool Compare(Element_140D1CF80&& tLeft, Element_140D1CF80&& tRight) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Less_140D1CF80;
Less_140D1CF80* sub_00000001400781C0(Less_140D1CF80* pDest, const Less_140D1CF80* pSource);   // 0x00000001400781C0

struct Less_140D1CF80
{
    Tagged14005F1C0 tWord;
    unsigned long long n08, n10, n18, n20;

    Less_140D1CF80(const Less_140D1CF80& tOther)
    {
        tWord.nValue = 1;
        sub_00000001400781C0(this, &tOther);
    }
    ~Less_140D1CF80()
    {
        Target_140D1CF80* pTarget = tWord.bHeap ? (Target_140D1CF80*)(tWord.nValue & ~1ull) : (Target_140D1CF80*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0(&tWord);
        }
    }
    bool operator()(Element_140D1CF80* pLeft, Element_140D1CF80* pRight)
    {
        Target_140D1CF80* pTarget = tWord.bHeap ? (Target_140D1CF80*)(tWord.nValue & ~1ull) : (Target_140D1CF80*)this;
        return pTarget->Compare((Element_140D1CF80&&)*pLeft, (Element_140D1CF80&&)*pRight);
    }
};

inline void PushHeap_140D1CF80(Element_140D1CF80* pFirst, long long nHole, long long nTop, Element_140D1CF80* pValue,
                               Less_140D1CF80 tLess)
{
    for (long long nIdx = (nHole - 1) >> 1; nHole > nTop && tLess(&pFirst[nIdx], pValue); nIdx = (nHole - 1) >> 1)
    {
        sub_0000000140D1C4E0(&pFirst[nHole], &pFirst[nIdx]);
        nHole = nIdx;
    }
    sub_0000000140D1C4E0(&pFirst[nHole], pValue);
}

// 0x0000000140D1CF80
void sub_0000000140D1CF80(Element_140D1CF80* pFirst, long long nHole, long long nBottom, Element_140D1CF80* pValue,
                          Less_140D1CF80 tLess)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (tLess(&pFirst[nIdx], &pFirst[nIdx - 1]))
            --nIdx;
        sub_0000000140D1C4E0(&pFirst[nHole], &pFirst[nIdx]);
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        sub_0000000140D1C4E0(&pFirst[nHole], &pFirst[nBottom - 1]);
        nHole = nBottom - 1;
    }
    PushHeap_140D1CF80(pFirst, nHole, nTop, pValue, tLess);
}
