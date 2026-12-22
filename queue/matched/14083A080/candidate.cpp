struct sub_00000001405533A0_Object { char _unk0x00[0xB8]; };

void sub_0000000140111C30(sub_00000001405533A0_Object* pObject, const sub_00000001405533A0_Object* pSource);   // 0x0000000140111C30
// iblis: differs this unit's own view of the types; same registers and sizes

struct Element_14083A080
{
    sub_00000001405533A0_Object tObject;
    int nValue;                             // 0xB8
    int nSecond;                            // 0xBC
    int nThird;                             // 0xC0
    bool bFirst;                            // 0xC4
    bool bSecond;                           // 0xC5
    bool bThird;                            // 0xC6
};

// Copies the elements in [pFirst, pLast) over the ones starting at pDest.
// 0x000000014083A080
void sub_000000014083A080(void* pThis, const Element_14083A080* pFirst, const Element_14083A080* pLast, Element_14083A080* pDest)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
            for (; pFirst != pLast; ++pFirst, ++pDest)
            {
                sub_0000000140111C30(&pDest->tObject, &pFirst->tObject);
                pDest->nValue = pFirst->nValue;
                pDest->nSecond = pFirst->nSecond;
                pDest->nThird = pFirst->nThird;
                pDest->bFirst = pFirst->bFirst;
                pDest->bSecond = pFirst->bSecond;
                pDest->bThird = pFirst->bThird;
            }
    }();
}
