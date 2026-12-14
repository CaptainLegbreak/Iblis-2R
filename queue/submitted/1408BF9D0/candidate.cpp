struct Element_1408BF9D0
{
    char aData[0xA0];
};

// Copies the elements of [pFirst, pLast) to pDest and returns the end of the copy.
// 0x00000001408BF9D0
Element_1408BF9D0* sub_00000001408BF9D0(Element_1408BF9D0* pFirst, Element_1408BF9D0* pLast, Element_1408BF9D0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
