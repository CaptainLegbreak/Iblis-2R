// Swaps two 0xA0-byte entries of the owner's array.
struct Entry_140506E80
{
    unsigned long long aWords[0x14];
};

struct Owner_140506E80
{
    char pad00[0x38];
    Entry_140506E80* pEntries;              // 0x38
};

// 0x0000000140506E80
void sub_0000000140506E80(Owner_140506E80* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140506E80* pSecond = &pThis->pEntries[nSecond];
    Entry_140506E80* pFirst = &pThis->pEntries[nFirst];
    Entry_140506E80 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
