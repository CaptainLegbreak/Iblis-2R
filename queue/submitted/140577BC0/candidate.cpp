struct Element_140577BC0 { char _unk0x00[0x20]; };
void sub_0000000140545710(Element_140577BC0* pElement);   // 0x0000000140545710

struct Owner_140577BC0
{
    char _unk0x00[0x38];
    Element_140577BC0* pFirst;   // 0x38
    Element_140577BC0* pLast;    // 0x40
};

// Clears a vector of 0x20-byte elements.
// 0x0000000140577BC0
void sub_0000000140577BC0(Owner_140577BC0* pThis)
{
    Element_140577BC0* pLast = pThis->pLast;
    for (Element_140577BC0* p = pThis->pFirst; p != pLast; ++p)
        sub_0000000140545710(p);
    pThis->pLast = pThis->pFirst;
}
