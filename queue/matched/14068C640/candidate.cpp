struct Member_140172A50
{
    void* pData;                            // 0x00
    char aUnk08[0x48 - 0x08];
};

void sub_0000000140172BD0(Member_140172A50* pThis, Member_140172A50* pOther);   // 0x0000000140172BD0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Point_14068C640
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int nValue;                             // 0x08
};

struct Element_14068C640
{
    Member_140172A50 tMember;               // 0x00
    Point_14068C640 tFirst;                 // 0x48
    Point_14068C640 tSecond;                // 0x54

    __forceinline Element_14068C640& operator=(const Element_14068C640& tOther)
    {
        sub_0000000140172BD0(&tMember, const_cast<Member_140172A50*>(&tOther.tMember));
        tFirst = tOther.tFirst;
        tSecond = tOther.tSecond;
        return *this;
    }
};

// Copies the elements of [pFirst, pLast) over the ones at pDest (the member through its copy helper, then the two
// points) and returns the end of the destination range.
// 0x000000014068C640
Element_14068C640* sub_000000014068C640(void* pContext, Element_14068C640* pFirst, Element_14068C640* pLast,
                                        Element_14068C640* pDest)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pFirst, pLast, pDest]() mutable -> Element_14068C640*
    {
        auto& pLast2 = pLast;
        for (; pFirst != pLast2; ++pDest, ++pFirst)
            *pDest = *pFirst;
        return pDest;
    }();
}
