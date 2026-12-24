struct sub_00000001404E4AF0_Object { char _unk0x00[0xB8]; };

void sub_00000001400F2880(sub_00000001404E4AF0_Object* pObject, const sub_00000001404E4AF0_Object* pSource);   // 0x00000001400F2880
// iblis: differs this unit's own view of the types; same registers and sizes

struct Element_1407C8D10
{
    sub_00000001404E4AF0_Object tObject;
    int nValue;
    bool bFlag;
};

// Copies the elements in [pFirst, pLast) over the ones starting at pDest.
// 0x00000001407C8D10
void sub_00000001407C8D10(void* pThis, const Element_1407C8D10* pFirst, const Element_1407C8D10* pLast, Element_1407C8D10* pDest)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
        {
            sub_00000001400F2880(&pDest->tObject, &pFirst->tObject);
            pDest->nValue = pFirst->nValue;
            pDest->bFlag = pFirst->bFlag;
        }
    }();
}
