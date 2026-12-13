struct Entry_140F04750
{
    char pad00[0x88];               // 0x00
    volatile int n88;               // 0x88
};

struct Manager_140F04750
{
    char pad00[0x1d8];              // 0x000
    Entry_140F04750*** pppPages;    // 0x1D8 pages of 512 entries
};

struct IdSpan_140F04750
{
    const int* pIds;
    int nCount;
};

void sub_0000000140EFBFE0(Manager_140F04750* pManager, IdSpan_140F04750* pSpan);   // 0x0000000140EFBFE0

struct Owner_140F04750
{
    char pad00[0x38];               // 0x00
    int nId;                        // 0x38
    char pad3C[0x90 - 0x3c];        // 0x3C
    Manager_140F04750* pManager;    // 0x90
};

// Passes one id to the manager when its entry exists and its 0x88 field is zero.
inline void NotifyOne_140F04750(Manager_140F04750* pManager, int nId)
{
    unsigned nSlot = nId & 0x1ff;
    Entry_140F04750* pEntry = pManager->pppPages[(unsigned)nId >> 9][nSlot];
    if (pEntry && !pEntry->n88)
    {
        IdSpan_140F04750 tSpan;
        tSpan.pIds = &nId;
        tSpan.nCount = 1;
        sub_0000000140EFBFE0(pManager, &tSpan);
    }
}

// 0x0000000140F04750
// Passes the owner's id to its manager when the id is set and its table entry is live.
void sub_0000000140F04750(Owner_140F04750* pOwner)
{
    int nId = pOwner->nId;
    if (nId >= 0)
        NotifyOne_140F04750(pOwner->pManager, nId);
}
