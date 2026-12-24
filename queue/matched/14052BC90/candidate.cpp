// Swaps two 0xB4-byte entries of the owner's array.
struct Entry_14052BC90
{
    unsigned int aWords[0x2D];
};

struct Owner_14052BC90
{
    char pad00[0x38];
    Entry_14052BC90* pEntries;              // 0x38
};

// 0x000000014052BC90
void sub_000000014052BC90(Owner_14052BC90* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14052BC90* pSecond = &pThis->pEntries[nSecond];
    Entry_14052BC90* pFirst = &pThis->pEntries[nFirst];
    Entry_14052BC90 tTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = tTemp;
}
