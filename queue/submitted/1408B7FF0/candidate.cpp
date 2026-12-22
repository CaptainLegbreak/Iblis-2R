struct sub_00000001405533A0_Object;
void sub_00000001408C6770(sub_00000001405533A0_Object* pObject, const sub_00000001405533A0_Object* pSource);   // 0x00000001408C6770
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_00000001405533A0_Object
{
    unsigned long long aData[0x18 / 8];

    sub_00000001405533A0_Object& operator=(const sub_00000001405533A0_Object& tOther)
    {
        sub_00000001408C6770(this, &tOther);
        return *this;
    }
};

struct Element_00000001408B7FF0
{
    sub_00000001405533A0_Object tObject;    // 0x00
    sub_00000001405533A0_Object tSecond;    // 0x18
};

// Copies the elements of [pFirst, pLast) over the ones at pDest.
// 0x00000001408B7FF0
void sub_00000001408B7FF0(void* pUnused, const Element_00000001408B7FF0* pFirst, const Element_00000001408B7FF0* pLast, Element_00000001408B7FF0* pDest)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
            for (; pFirst != pLast; ++pFirst, ++pDest)
            {
                *pDest = *pFirst;
            }
    }();
}
