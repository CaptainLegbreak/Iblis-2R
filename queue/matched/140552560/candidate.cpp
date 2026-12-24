struct Member_140172A50
{
    void* pData;                            // 0x00
    char aUnk08[0x58 - 0x08];
};

struct Inner_1404B0A80
{
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

struct Point_140552560
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int nValue;                             // 0x08
};

struct Element_140552560
{
    Member_140172A50 tMember;               // 0x00
    int nKind;                              // 0x58
    Point_140552560 tPoint;                 // 0x5C

    __forceinline Element_140552560& operator=(const Element_140552560& tOther)
    {
        ((Inner_1404B0A80*)&tMember)->Inner_1404B0A80::Inner_1404B0A80((Inner_1404B0A80&&)tOther.tMember);
        nKind = tOther.nKind;
        tPoint = tOther.tPoint;
        return *this;
    }
};

// Copies the elements of [pFirst, pLast) over the ones at pDest (the member through its copy helper, then the kind
// and the point) and returns the end of the destination range.
// 0x0000000140552560
Element_140552560* sub_0000000140552560(void* pContext, Element_140552560* pFirst, Element_140552560* pLast,
                                        Element_140552560* pDest)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pFirst, pLast, pDest]() mutable -> Element_140552560*
    {
        auto& pLast2 = pLast;
        for (; pFirst != pLast2; ++pDest, ++pFirst)
            *pDest = *pFirst;
        return pDest;
    }();
}
