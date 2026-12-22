// Swaps two 0xA0-byte entries of the owner's array.
struct Entry_140575890
{
    unsigned long long aWords[0x14];
};

struct Owner_140575890
{
    char pad00[0x38];
    Entry_140575890* pEntries;              // 0x38
};

// 0x0000000140575890
void sub_0000000140575890(Owner_140575890* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140575890* pSecond = &pThis->pEntries[nSecond];
    Entry_140575890* pFirst = &pThis->pEntries[nFirst];
    Entry_140575890 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
