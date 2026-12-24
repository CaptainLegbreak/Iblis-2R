struct sub_00000001404E4AF0_Object;
void sub_0000000140855270(sub_00000001404E4AF0_Object* pObject, const sub_00000001404E4AF0_Object* pSource);   // 0x0000000140855270
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_00000001404E4AF0_Object
{
    unsigned long long aData[0x18 / 8];

    sub_00000001404E4AF0_Object& operator=(const sub_00000001404E4AF0_Object& tOther)
    {
        sub_0000000140855270(this, &tOther);
        return *this;
    }
};

struct Element_0000000140846AF0
{
    sub_00000001404E4AF0_Object tObject;    // 0x00
    sub_00000001404E4AF0_Object tSecond;    // 0x18
};

// Copies the elements of [pFirst, pLast) over the ones at pDest.
// 0x0000000140846AF0
void sub_0000000140846AF0(void* pUnused, const Element_0000000140846AF0* pFirst, const Element_0000000140846AF0* pLast, Element_0000000140846AF0* pDest)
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
