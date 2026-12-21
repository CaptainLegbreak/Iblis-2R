struct Entry_1405A0680
{
    unsigned long long aData[13];           // 0x00
};

template <class T>
inline void Swap_1405A0680(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

class Table_1405A0680
{
public:
    void SwapEntries(unsigned long long nFirst, unsigned long long nSecond);

    char unk0x00[0x38];
    Entry_1405A0680* pEntries;              // 0x38
};

// Swaps two 0x68-byte entries.
// 0x00000001405A0680
void Table_1405A0680::SwapEntries(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_1405A0680(pEntries[nFirst], pEntries[nSecond]);
}
