struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0

struct Span_00000001410494B0
{
    const unsigned int* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Array_00000001410494B0
{
    unsigned int nCount;                    // 0x00  top bit: pHeap holds the values
    union
    {
        unsigned int* pHeap;                // 0x08
        unsigned char aInline[0x20];        // 0x08
    };

    unsigned int Count() const { return nCount & 0x7FFFFFFF; }
    const unsigned int* Data() const
    {
        if ((int)nCount < 0)
            return pHeap;
        return (const unsigned int*)(((unsigned long long)this + 0xB) & ~3ull);
    }
    Span_00000001410494B0 View() const
    {
        Span_00000001410494B0 tView;
        const unsigned int n = Count();
        tView.pData = Data();
        tView.nCount = n;
        return tView;
    }

    void sub_00000001410494B0(const Span_00000001410494B0& tSource);   // 0x00000001410494B0

    Array_00000001410494B0(const Array_00000001410494B0& tOther) : nCount(0) { sub_00000001410494B0(tOther.View()); }
    ~Array_00000001410494B0() { sub_000000014077F7A0((SmallArray_000000014077F7A0*)this); }
    Array_00000001410494B0& operator=(const Array_00000001410494B0& tOther)
    {
        if (&tOther != this)
            sub_00000001410494B0(tOther.View());
        return *this;
    }
};

template <typename T> inline void Swap(T& tFirst, T& tSecond)
{
    T tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}

struct Set_141047D30
{
    Array_00000001410494B0 tValues;         // 0x00
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    int n34;                                // 0x34
};

// Exchanges the contents of two sets.
// 0x0000000141047D30
void sub_0000000141047D30(Set_141047D30* pThis, Set_141047D30* pOther)
{
    Swap(pThis->tValues, pOther->tValues);
    Swap(pThis->n28, pOther->n28);
    Swap(pThis->n2C, pOther->n2C);
    Swap(pThis->n34, pOther->n34);
    Swap(pThis->n30, pOther->n30);
}
