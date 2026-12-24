struct Element_140171D20
{
    char aData[0x250];
};

struct Owner_140171D20
{
    char aUnk00[0x38];
    Element_140171D20* pFirst;   // 0x38
    Element_140171D20* pLast;    // 0x40
};

void sub_0000000140172750(Element_140171D20* pElement);   // 0x0000000140172750

// Destroys every element of the vector and empties it.
// 0x0000000140171D20
void sub_0000000140171D20(Owner_140171D20* pThis)
{
    Element_140171D20* pLast = pThis->pLast;
    for (Element_140171D20* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_0000000140172750(pElement);
    pThis->pLast = pThis->pFirst;
}
