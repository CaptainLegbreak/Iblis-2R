struct sub_00000001404E4AF0_Object;
void sub_00000001400F2880(sub_00000001404E4AF0_Object* pObject, const sub_00000001404E4AF0_Object* pSource);   // 0x00000001400F2880
// iblis: differs this unit's own view of the types; same registers and sizes

struct sub_00000001404E4AF0_Object
{
    unsigned long long aData[0xB8 / 8];

    sub_00000001404E4AF0_Object& operator=(const sub_00000001404E4AF0_Object& tOther)
    {
        sub_00000001400F2880(this, &tOther);
        return *this;
    }
};

struct Element_00000001408467D0
{
    sub_00000001404E4AF0_Object tObject;    // 0x00
    bool bFlag;                             // 0xB8
};

// Copies the elements of [pFirst, pLast) over the ones at pDest.
// 0x00000001408467D0
void sub_00000001408467D0(void* pUnused, const Element_00000001408467D0* pFirst, const Element_00000001408467D0* pLast, Element_00000001408467D0* pDest)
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
