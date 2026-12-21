// 0x00000001408D52D0  reports whether any of the eight optional slots holds an entry whose state byte is 0 or 1.

struct Entry_1408D52D0
{
    char aUnk00[0x04];
    volatile unsigned char nState;      // 0x04
};

struct Owner_1408D52D0
{
    char aUnk00[0x28];
    Entry_1408D52D0* apEntries[8];      // 0x28
};

static inline bool IsPending_1408D52D0(const Entry_1408D52D0* pEntry)
{
    return pEntry && (pEntry->nState == 0 || pEntry->nState == 1);
}

// 0x00000001408D52D0
bool sub_00000001408D52D0(const Owner_1408D52D0* pThis)
{
    return IsPending_1408D52D0(pThis->apEntries[0]) || IsPending_1408D52D0(pThis->apEntries[1])
        || IsPending_1408D52D0(pThis->apEntries[2]) || IsPending_1408D52D0(pThis->apEntries[3])
        || IsPending_1408D52D0(pThis->apEntries[4]) || IsPending_1408D52D0(pThis->apEntries[5])
        || IsPending_1408D52D0(pThis->apEntries[6]) || IsPending_1408D52D0(pThis->apEntries[7]);
}
