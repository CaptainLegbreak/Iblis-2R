struct alignas(16) Entry_1405778E0
{
    unsigned char aData[0x30];  // 0x00
};

class Array_1405778E0
{
public:
    char pad00[0x38];           // 0x00
    Entry_1405778E0* pEntries;         // 0x38

    void sub_00000001405778E0(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x00000001405778E0
void Array_1405778E0::sub_00000001405778E0(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1405778E0* pSecond = &pEntries[nSecond];
    Entry_1405778E0* pFirst = &pEntries[nFirst];
    const Entry_1405778E0 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
