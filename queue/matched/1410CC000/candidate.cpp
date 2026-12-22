struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

struct Span_00000001410CD780
{
    const unsigned int* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Array_00000001410CD780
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
    Span_00000001410CD780 View() const
    {
        Span_00000001410CD780 tView;
        const unsigned int n = Count();
        tView.pData = Data();
        tView.nCount = n;
        return tView;
    }

    void sub_00000001410CD780(const Span_00000001410CD780& tSource);   // 0x00000001410CD780

    Array_00000001410CD780(const Array_00000001410CD780& tOther) : nCount(0) { sub_00000001410CD780(tOther.View()); }
    ~Array_00000001410CD780() { sub_00000001407F08C0((SmallArray_00000001407F08C0*)this); }
    Array_00000001410CD780& operator=(const Array_00000001410CD780& tOther)
    {
        if (&tOther != this)
            sub_00000001410CD780(tOther.View());
        return *this;
    }
};

template <typename T> inline void Swap(T& tFirst, T& tSecond)
{
    T tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}

struct Set_1410CC000
{
    Array_00000001410CD780 tValues;         // 0x00
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    int n34;                                // 0x34
};

// Exchanges the contents of two sets.
// 0x00000001410CC000
void sub_00000001410CC000(Set_1410CC000* pThis, Set_1410CC000* pOther)
{
    Swap(pThis->tValues, pOther->tValues);
    Swap(pThis->n28, pOther->n28);
    Swap(pThis->n2C, pOther->n2C);
    Swap(pThis->n34, pOther->n34);
    Swap(pThis->n30, pOther->n30);
}
