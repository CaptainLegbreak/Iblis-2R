struct sub_00000001405533A0_Object { char _unk0x00[0xB8]; };

void sub_0000000140111C30(sub_00000001405533A0_Object* pObject, const sub_00000001405533A0_Object* pSource);   // 0x0000000140111C30
// iblis: differs this unit's own view of the types; same registers and sizes

struct Element_140839ED0
{
    sub_00000001405533A0_Object tObject;
    int nValue;
    bool bFlag;
};

// Copies the elements in [pFirst, pLast) over the ones starting at pDest.
// 0x0000000140839ED0
void sub_0000000140839ED0(void* pThis, const Element_140839ED0* pFirst, const Element_140839ED0* pLast, Element_140839ED0* pDest)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
        {
            sub_0000000140111C30(&pDest->tObject, &pFirst->tObject);
            pDest->nValue = pFirst->nValue;
            pDest->bFlag = pFirst->bFlag;
        }
    }();
}
