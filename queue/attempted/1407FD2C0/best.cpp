// Two small arrays of 16-byte entries are equal: the same count, and each pair of entries with the same kind
// and equal by 0x1407FCAD0.
struct Entry_1407FD2C0
{
    unsigned long long nValue;              // 0x00
    int nKind;                              // 0x08
    unsigned int nPad;                      // 0x0C
};
bool sub_00000001407FCAD0(const Entry_1407FD2C0* pLeft, const Entry_1407FD2C0* pRight);   // 0x00000001407FCAD0

// A growable array that keeps its first element inside itself.
struct SmallArray_1407FD2C0
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Entry_1407FD2C0* pElements;         // 0x08
        unsigned char aInline[1 * sizeof(Entry_1407FD2C0) + 7];
    };

    __forceinline const Entry_1407FD2C0* Elements() const
    {
        return (nCountAndFlag & 0x80000000) ? pElements
                                            : (const Entry_1407FD2C0*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
};

// 0x00000001407FD2C0
bool sub_00000001407FD2C0(const SmallArray_1407FD2C0* pLeft, const SmallArray_1407FD2C0* pRight)
{
    if (pLeft->Count() != pRight->Count())
        return false;
    for (unsigned int i = 0; i < pLeft->Count(); ++i)
    {
        if (pLeft->Elements()[i].nKind != pRight->Elements()[i].nKind)
            return false;
        if (!sub_00000001407FCAD0(&pLeft->Elements()[i], &pRight->Elements()[i]))
            return false;
    }
    return true;
}
