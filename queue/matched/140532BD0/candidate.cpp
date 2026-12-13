struct Entry_140532BD0 { int aValues[11]; };

struct Table_140532BD0
{
    char _unk0x00[0x38];
    Entry_140532BD0* pEntries;   // 0x38
};

template <typename T> inline void Swap_140532BD0(T& left, T& right)
{
    T tTemp = left;
    left = right;
    right = tTemp;
}

// Swaps two entries.
// 0x0000000140532BD0
void sub_0000000140532BD0(Table_140532BD0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_140532BD0(pThis->pEntries[nFirst], pThis->pEntries[nSecond]);
}
