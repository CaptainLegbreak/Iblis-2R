struct Element_14084E4D0
{
    char aData[0xA0];
};

// Copies the elements of [pFirst, pLast) to pDest and returns the end of the copy.
// 0x000000014084E4D0
Element_14084E4D0* sub_000000014084E4D0(Element_14084E4D0* pFirst, Element_14084E4D0* pLast, Element_14084E4D0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
