// Swaps two 0x6C-byte entries of the object's array.
struct Entry_14059E750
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

struct Owner_14059E750
{
    char unk0x00[0x38];
    Entry_14059E750* pEntries;              // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x000000014059E750
void Owner_14059E750::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    SwapValues(pEntries[nFirst], pEntries[nSecond]);
}
