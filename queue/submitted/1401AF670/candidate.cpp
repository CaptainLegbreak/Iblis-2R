struct Element_1401AF670
{
    char aData[0x250];
};

struct Owner_1401AF670
{
    char aUnk00[0x38];
    Element_1401AF670* pFirst;   // 0x38
    Element_1401AF670* pLast;    // 0x40
};

void sub_00000001401B00A0(Element_1401AF670* pElement);   // 0x00000001401B00A0

// Destroys every element of the vector and empties it.
// 0x00000001401AF670
void sub_00000001401AF670(Owner_1401AF670* pThis)
{
    Element_1401AF670* pLast = pThis->pLast;
    for (Element_1401AF670* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_00000001401B00A0(pElement);
    pThis->pLast = pThis->pFirst;
}
