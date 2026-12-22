struct Member_1401B03A0
{
    void* pData;                            // 0x00
    char aUnk08[0x48 - 0x08];
};

void sub_00000001401B0520(Member_1401B03A0* pThis, Member_1401B03A0* pOther);   // 0x00000001401B0520
// iblis: differs this unit's own view of the types; same registers and sizes

struct Point_1406FC270
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int nValue;                             // 0x08
};

struct Element_1406FC270
{
    Member_1401B03A0 tMember;               // 0x00
    Point_1406FC270 tFirst;                 // 0x48
    Point_1406FC270 tSecond;                // 0x54

    __forceinline Element_1406FC270& operator=(const Element_1406FC270& tOther)
    {
        sub_00000001401B0520(&tMember, const_cast<Member_1401B03A0*>(&tOther.tMember));
        tFirst = tOther.tFirst;
        tSecond = tOther.tSecond;
        return *this;
    }
};

// Copies the elements of [pFirst, pLast) over the ones at pDest (the member through its copy helper, then the two
// points) and returns the end of the destination range.
// 0x00000001406FC270
Element_1406FC270* sub_00000001406FC270(void* pContext, Element_1406FC270* pFirst, Element_1406FC270* pLast,
                                        Element_1406FC270* pDest)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pFirst, pLast, pDest]() mutable -> Element_1406FC270*
    {
        auto& pLast2 = pLast;
        for (; pFirst != pLast2; ++pDest, ++pFirst)
            *pDest = *pFirst;
        return pDest;
    }();
}
