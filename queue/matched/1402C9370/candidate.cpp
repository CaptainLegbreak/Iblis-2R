struct Counter_1402C9370
{
    char aUnk00[0x28];
    unsigned short aCounts[0x24];   // 0x28
    unsigned char nLevel;           // 0x70
};

typedef void (*Handler_1402C9370)(unsigned char nOwner, Counter_1402C9370* pCounter);

void sub_00000001402C9230(unsigned char nOwner, Counter_1402C9370* pCounter, int nCount);   // 0x00000001402C9230

// 0x000000014163D740
extern Handler_1402C9370 const g_000000014163D740[];

inline bool sub_00000001402C9370_AllClear(Counter_1402C9370* pCounter, unsigned char nIndex)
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
// 0x00000001402C9370
void sub_00000001402C9370(unsigned char nOwner, Counter_1402C9370* pCounter, unsigned char nIndex)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        sub_00000001402C9230(nOwner, pCounter, nIndex + 1);
        if (pCounter->nLevel >= nIndex && sub_00000001402C9370_AllClear(pCounter, nIndex))
        {
            g_000000014163D740[nIndex](nOwner, pCounter);
        }
        ++pCounter->aCounts[nIndex];
    }();
}
