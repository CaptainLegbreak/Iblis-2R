// Comparator: a callback and the two values passed along to it.
struct Compare_1400F2E10
{
    int (*pfnLess)(void* pLeft, void* pRight, int nArg1, int nArg2);   // 0x00
    int nArg2;                              // 0x08
    int nArg1;                              // 0x0C

    bool operator()(void* const& pLeft, void* const& pRight) const
    {
        int (*pfn)(void*, void*, int, int) = pfnLess;
        int n2 = nArg2;
        int n1 = nArg1;
        return pfn(pLeft, pRight, n1, n2) != 0;
    }
};

// Median of three for the sort: returns whichever of a, b and c holds the middle element.
// 0x00000001400F2E10
void** sub_00000001400F2E10(void** a, void** b, void** c, Compare_1400F2E10* pLess)
{
    if ((*pLess)(*a, *b))
    {
        if ((*pLess)(*b, *c))
            return b;
        if ((*pLess)(*a, *c))
            return c;
        return a;
    }
    if ((*pLess)(*a, *c))
        return a;
    if ((*pLess)(*b, *c))
        return c;
    return b;
}
