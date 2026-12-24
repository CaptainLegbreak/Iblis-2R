struct Entry_1404D9C00
{
    unsigned char aData[0x30];  // 0x00
};

class Array_1404D9C00
{
public:
    char pad00[0x38];           // 0x00
    Entry_1404D9C00* pEntries;         // 0x38

    void sub_00000001404D9C00(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x00000001404D9C00
void Array_1404D9C00::sub_00000001404D9C00(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1404D9C00* pSecond = &pEntries[nSecond];
    Entry_1404D9C00* pFirst = &pEntries[nFirst];
    const Entry_1404D9C00 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
