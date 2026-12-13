struct Entry_140548450
{
    unsigned char aData[0x30];  // 0x00
};

class Array_140548450
{
public:
    char pad00[0x38];           // 0x00
    Entry_140548450* pEntries;         // 0x38

    void sub_0000000140548450(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x0000000140548450
void Array_140548450::sub_0000000140548450(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140548450* pSecond = &pEntries[nSecond];
    Entry_140548450* pFirst = &pEntries[nFirst];
    const Entry_140548450 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
