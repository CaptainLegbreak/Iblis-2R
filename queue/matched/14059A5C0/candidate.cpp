// Swaps two 0xB4-byte entries of the owner's array.
struct Entry_14059A5C0
{
    unsigned int aWords[0x2D];
};

struct Owner_14059A5C0
{
    char pad00[0x38];
    Entry_14059A5C0* pEntries;              // 0x38
};

// 0x000000014059A5C0
void sub_000000014059A5C0(Owner_14059A5C0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14059A5C0* pSecond = &pThis->pEntries[nSecond];
    Entry_14059A5C0* pFirst = &pThis->pEntries[nFirst];
    Entry_14059A5C0 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
