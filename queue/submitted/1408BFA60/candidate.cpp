struct Element_1408BFA60
{
    int aValues[27];
};

// Copies the range [pFirst, pLast) to pDest and returns the end of the copy.
// 0x00000001408BFA60
Element_1408BFA60* sub_00000001408BFA60(const Element_1408BFA60* pFirst, const Element_1408BFA60* pLast, Element_1408BFA60* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
