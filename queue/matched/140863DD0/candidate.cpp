// 0x0000000140863DD0  reports whether any of the eight optional slots holds an entry whose state byte is 0 or 1.

struct Entry_140863DD0
{
    char aUnk00[0x04];
    volatile unsigned char nState;      // 0x04
};

struct Owner_140863DD0
{
    char aUnk00[0x28];
    Entry_140863DD0* apEntries[8];      // 0x28
};

static inline bool IsPending_140863DD0(const Entry_140863DD0* pEntry)
{
    return pEntry && (pEntry->nState == 0 || pEntry->nState == 1);
}

// 0x0000000140863DD0
bool sub_0000000140863DD0(const Owner_140863DD0* pThis)
{
    return IsPending_140863DD0(pThis->apEntries[0]) || IsPending_140863DD0(pThis->apEntries[1])
        || IsPending_140863DD0(pThis->apEntries[2]) || IsPending_140863DD0(pThis->apEntries[3])
        || IsPending_140863DD0(pThis->apEntries[4]) || IsPending_140863DD0(pThis->apEntries[5])
        || IsPending_140863DD0(pThis->apEntries[6]) || IsPending_140863DD0(pThis->apEntries[7]);
}
