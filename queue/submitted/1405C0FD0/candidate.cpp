struct Member_1401B03A0
{
    void* pData;                            // 0x00
    char aUnk08[0x58 - 0x08];
};

struct Inner_14051EDB0
{
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct Point_1405C0FD0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int nValue;                             // 0x08
};

struct Element_1405C0FD0
{
    Member_1401B03A0 tMember;               // 0x00
    int nKind;                              // 0x58
    Point_1405C0FD0 tPoint;                 // 0x5C

    __forceinline Element_1405C0FD0& operator=(const Element_1405C0FD0& tOther)
    {
        ((Inner_14051EDB0*)&tMember)->Inner_14051EDB0::Inner_14051EDB0((Inner_14051EDB0&&)tOther.tMember);
        nKind = tOther.nKind;
        tPoint = tOther.tPoint;
        return *this;
    }
};

// Copies the elements of [pFirst, pLast) over the ones at pDest (the member through its copy helper, then the kind
// and the point) and returns the end of the destination range.
// 0x00000001405C0FD0
Element_1405C0FD0* sub_00000001405C0FD0(void* pContext, Element_1405C0FD0* pFirst, Element_1405C0FD0* pLast,
                                        Element_1405C0FD0* pDest)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pFirst, pLast, pDest]() mutable -> Element_1405C0FD0*
    {
        auto& pLast2 = pLast;
        for (; pFirst != pLast2; ++pDest, ++pFirst)
            *pDest = *pFirst;
        return pDest;
    }();
}
