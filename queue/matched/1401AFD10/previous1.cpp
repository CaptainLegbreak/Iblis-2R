struct Element_1401AFD10 { char _unk0x00[0x80]; };
void sub_00000001401B0410(Element_1401AFD10* pElement);   // 0x00000001401B0410

struct Owner_1401AFD10
{
    char _unk0x00[0x38];
    Element_1401AFD10* pFirst;   // 0x38
    Element_1401AFD10* pLast;    // 0x40
};

// Clears a vector of 0x80-byte elements.
// 0x00000001401AFD10
void sub_00000001401AFD10(Owner_1401AFD10* pThis)
{
    Element_1401AFD10* pLast = pThis->pLast;
    for (Element_1401AFD10* p = pThis->pFirst; p != pLast; ++p)
        sub_00000001401B0410(p);
    pThis->pLast = pThis->pFirst;
}
