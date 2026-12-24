struct Entry_1404C4330 { int aValues[11]; };

struct Table_1404C4330
{
    char _unk0x00[0x38];
    Entry_1404C4330* pEntries;   // 0x38
};

template <typename T> inline void Swap_1404C4330(T& left, T& right)
{
    T tTemp = left;
    left = right;
    right = tTemp;
}

// Swaps two entries.
// 0x00000001404C4330
void sub_00000001404C4330(Table_1404C4330* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_1404C4330(pThis->pEntries[nFirst], pThis->pEntries[nSecond]);
}
