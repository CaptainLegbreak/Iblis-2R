// A 24-byte entry keyed by the dword at +0x10.
struct Entry_140A4B2D0
{
    unsigned long long n00;             // 0x00
    unsigned long long n08;             // 0x08
    unsigned int nKey;                  // 0x10
    unsigned int n14;                   // 0x14
};

struct Owner_140A4B2D0
{
    char unk0x000[0xC00];
    Entry_140A4B2D0* pActive;           // 0xC00
    Entry_140A4B2D0* pMoved;            // 0xC08
    unsigned int nActive;               // 0xC10
    unsigned int nMoved;                // 0xC14
};

// Moves every active entry whose key bit is set in nMask to the moved list, replacing an entry with the same key
// there, and removes it from the active list by moving the last active entry into its place.
// 0x0000000140A4B2D0
void sub_0000000140A4B2D0(Owner_140A4B2D0* pThis, unsigned long long nMask)
{
    if (!nMask)
        return;
    for (unsigned long long i = pThis->nActive; i != 0; --i)
    {
        Entry_140A4B2D0* pEntry = &pThis->pActive[i - 1];
        if (nMask & (1ull << pEntry->nKey))
        {
            Entry_140A4B2D0* pMoved = pThis->pMoved;
            Entry_140A4B2D0* pEnd = pMoved + pThis->nMoved;
            for (; pMoved != pEnd; ++pMoved)
                if (pMoved->nKey == pEntry->nKey)
                    break;
            if (pMoved != pEnd)
                *pMoved = *pEntry;
            else
            {
                *pEnd = *pEntry;
                ++pThis->nMoved;
            }
            *pEntry = pThis->pActive[pThis->nActive - 1];
            --pThis->nActive;
        }
    }
}
