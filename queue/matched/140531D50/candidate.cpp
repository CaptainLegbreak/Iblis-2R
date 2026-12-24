struct Entry_140531D50
{
    unsigned long long aData[13];           // 0x00
};

template <class T>
inline void Swap_140531D50(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

class Table_140531D50
{
public:
    void SwapEntries(unsigned long long nFirst, unsigned long long nSecond);

    char unk0x00[0x38];
    Entry_140531D50* pEntries;              // 0x38
};

// Swaps two 0x68-byte entries.
// 0x0000000140531D50
void Table_140531D50::SwapEntries(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_140531D50(pEntries[nFirst], pEntries[nSecond]);
}
