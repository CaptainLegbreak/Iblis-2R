struct Vector_14053CB70
{
    void* pFirst;                       // 0x00
    void* pLast;                        // 0x08
    void* pEnd;                         // 0x10
};
void sub_0000000140539FE0(Vector_14053CB70* pThis, Vector_14053CB70* pOther);   // 0x0000000140539FE0

struct Element_14053CB70
{
    long long nKey;                     // 0x00
    Vector_14053CB70 tValues;           // 0x08
};

// Moves the range [pFirst, pLast) into uninitialised storage at pDest; returns the end of the destination.
// 0x000000014053CB70
Element_14053CB70* sub_000000014053CB70(Element_14053CB70* pFirst, Element_14053CB70* pLast, Element_14053CB70* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->nKey = pFirst->nKey;
        Vector_14053CB70* pValues = &pDest->tValues;
        pValues->pFirst = nullptr;
        pValues->pLast = nullptr;
        pValues->pEnd = nullptr;
        sub_0000000140539FE0(pValues, &pFirst->tValues);
    }
    return pDest;
}
