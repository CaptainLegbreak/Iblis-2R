struct Entry_140575740
{
    int aValues[9];                         // 0x00
};

struct List_140575740
{
    char pad00[0x38];
    Entry_140575740* pEntries;              // 0x38
};

template <class T>
inline void Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

// 0x0000000140575740
void sub_0000000140575740(List_140575740* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pList->pEntries[nFirst], pList->pEntries[nSecond]);
}
