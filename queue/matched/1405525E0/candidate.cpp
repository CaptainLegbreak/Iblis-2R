struct Member_140172A50
{
    void* pData;                            // 0x00
    char aUnk08[0x58 - 0x08];
};

struct Inner_1404B0A80
{
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

struct Point_1405525E0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int nValue;                             // 0x08
};

struct Element_1405525E0
{
    Member_140172A50 tMember;               // 0x00
    int nKind;                              // 0x58
    Point_1405525E0 tPoint;                 // 0x5C
    bool bFlag;                             // 0x68

    __forceinline Element_1405525E0& operator=(const Element_1405525E0& tOther)
    {
        ((Inner_1404B0A80*)&tMember)->Inner_1404B0A80::Inner_1404B0A80((Inner_1404B0A80&&)tOther.tMember);
        nKind = tOther.nKind;
        tPoint = tOther.tPoint;
        bFlag = tOther.bFlag;
        return *this;
    }
};

// Copies the elements of [pFirst, pLast) over the ones at pDest (the member through its copy helper, then the kind
// and the point) and returns the end of the destination range.
// 0x00000001405525E0
Element_1405525E0* sub_00000001405525E0(void* pContext, Element_1405525E0* pFirst, Element_1405525E0* pLast,
                                        Element_1405525E0* pDest)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pFirst, pLast, pDest]() mutable -> Element_1405525E0*
    {
        auto& pLast2 = pLast;
        for (; pFirst != pLast2; ++pDest, ++pFirst)
            *pDest = *pFirst;
        return pDest;
    }();
}
