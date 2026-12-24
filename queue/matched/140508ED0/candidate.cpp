struct alignas(16) Entry_140508ED0
{
    unsigned char aData[0x30];  // 0x00
};

class Array_140508ED0
{
public:
    char pad00[0x38];           // 0x00
    Entry_140508ED0* pEntries;         // 0x38

    void sub_0000000140508ED0(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x0000000140508ED0
void Array_140508ED0::sub_0000000140508ED0(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140508ED0* pSecond = &pEntries[nSecond];
    Entry_140508ED0* pFirst = &pEntries[nFirst];
    const Entry_140508ED0 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
