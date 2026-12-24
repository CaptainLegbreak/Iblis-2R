// Swaps two 0x6C-byte entries of the object's array.
struct Entry_14052FE20
{
    unsigned int aData[0x6C / 4];
};

template <typename T>
inline void SwapValues(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

struct Owner_14052FE20
{
    char unk0x00[0x38];
    Entry_14052FE20* pEntries;              // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x000000014052FE20
void Owner_14052FE20::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    SwapValues(pEntries[nFirst], pEntries[nSecond]);
}
