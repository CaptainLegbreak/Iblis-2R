struct Object_14053E5D0
{
    char unk0x000[0x1F8];                   // 0x00
    int nOrder;                             // 0x1F8
};
struct Entry_14053E5D0
{
    Object_14053E5D0* pObject;              // 0x00
    void* pValue;                           // 0x08

    Entry_14053E5D0(const Entry_14053E5D0&) = default;
    Entry_14053E5D0& operator=(const Entry_14053E5D0& t) { pObject = t.pObject; pValue = t.pValue; return *this; }
};
struct Less
{
    bool operator()(Entry_14053E5D0 tLeft, Entry_14053E5D0 tRight) const { return tLeft.pObject->nOrder < tRight.pObject->nOrder; }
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
// 0x000000014053EF80
Entry_14053E5D0* sub_000000014053EF80(Entry_14053E5D0* pFirst, Entry_14053E5D0* pLast, Less tLess)
{
    Entry_14053E5D0* const pMiddle = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther(pFirst, pMiddle, pLast, tLess);
}
