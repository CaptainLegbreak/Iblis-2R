struct Element_14084E560
{
    int aValues[27];
};

// Copies the range [pFirst, pLast) to pDest and returns the end of the copy.
// 0x000000014084E560
Element_14084E560* sub_000000014084E560(const Element_14084E560* pFirst, const Element_14084E560* pLast, Element_14084E560* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
