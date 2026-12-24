struct Counter_14027FE90
{
    char aUnk00[0x28];
    unsigned short aCounts[0x24];   // 0x28
    unsigned char nLevel;           // 0x70
};

typedef void (*Handler_14027FE90)(unsigned char nOwner, Counter_14027FE90* pCounter);

void sub_000000014027FD50(unsigned char nOwner, Counter_14027FE90* pCounter, int nCount);   // 0x000000014027FD50

// 0x000000014156F828
extern Handler_14027FE90 const g_000000014156F828[];

inline bool sub_000000014027FE90_AllClear(Counter_14027FE90* pCounter, unsigned char nIndex)
{
    for (long long i = 0; i <= nIndex; ++i)
    {
        if (pCounter->aCounts[i] != 0)
        {
            return false;
        }
    }
    return true;
}

// Bumps the counter at the given index; when no counter up to it is set yet and the level allows it, runs the index's handler first.
// 0x000000014027FE90
void sub_000000014027FE90(unsigned char nOwner, Counter_14027FE90* pCounter, unsigned char nIndex)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        sub_000000014027FD50(nOwner, pCounter, nIndex + 1);
        if (pCounter->nLevel >= nIndex && sub_000000014027FE90_AllClear(pCounter, nIndex))
        {
            g_000000014156F828[nIndex](nOwner, pCounter);
        }
        ++pCounter->aCounts[nIndex];
    }();
}
