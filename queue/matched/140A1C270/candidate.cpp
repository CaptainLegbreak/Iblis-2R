typedef void* Item;
struct Less
{
    void* pOwner;                           // 0x00
    void* pContext;                         // 0x08

    __declspec(noalias) bool sub_0000000140A1A2F0(void* pLeft, void* pRight) const;   // 0x0000000140A1A2F0
    bool operator()(const Item& pLeft, const Item& pRight) const { return sub_0000000140A1A2F0(pLeft, pRight); }
};
template<class T, class L> __forceinline T* Median3(T* p1, T* p2, T* p3, L tLess)
{
    if (tLess(*p1, *p2))
    {
        if (tLess(*p2, *p3))
            return p2;
        if (tLess(*p1, *p3))
            return p3;
        return p1;
    }
    if (tLess(*p1, *p3))
        return p1;
    if (tLess(*p2, *p3))
        return p3;
    return p2;
}
template<class T, class L> __forceinline T* Ninther(T* pFirst, T* pMiddle, T* pLast, L tLess)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    T* const p1 = Median3(pFirst, pFirst + nStep, pFirst + 2 * nStep, tLess);
    T* const p2 = Median3(pMiddle - nStep, pMiddle, pMiddle + nStep, tLess);
    T* const p3 = Median3(pLast - 2 * nStep, pLast - nStep, pLast, tLess);
    return Median3(p1, p2, p3, tLess);
}

// Finds a pivot for a sort: the median of three medians, each of three entries evenly apart.
// 0x0000000140A1C270
Item* sub_0000000140A1C270(Item* pFirst, Item* pLast, Less tLess)
{
    Item* const pMiddle = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther(pFirst, pMiddle, pLast, tLess);
}
