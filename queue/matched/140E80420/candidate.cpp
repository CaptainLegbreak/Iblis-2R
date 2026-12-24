struct Entry_140E80420
{
    char pad00[0x88];               // 0x00
    volatile int n88;               // 0x88
};

struct Manager_140E80420
{
    char pad00[0x1d8];              // 0x000
    Entry_140E80420*** pppPages;    // 0x1D8 pages of 512 entries
};

struct IdSpan_140E80420
{
    const int* pIds;
    int nCount;
};

void sub_0000000140E77CB0(Manager_140E80420* pManager, IdSpan_140E80420* pSpan);   // 0x0000000140E77CB0

struct Owner_140E80420
{
    char pad00[0x38];               // 0x00
    int nId;                        // 0x38
    char pad3C[0x90 - 0x3c];        // 0x3C
    Manager_140E80420* pManager;    // 0x90
};

// Passes one id to the manager when its entry exists and its 0x88 field is zero.
inline void NotifyOne_140E80420(Manager_140E80420* pManager, int nId)
{
    unsigned nSlot = nId & 0x1ff;
    Entry_140E80420* pEntry = pManager->pppPages[(unsigned)nId >> 9][nSlot];
    if (pEntry && !pEntry->n88)
    {
        IdSpan_140E80420 tSpan;
        tSpan.pIds = &nId;
        tSpan.nCount = 1;
        sub_0000000140E77CB0(pManager, &tSpan);
    }
}

// 0x0000000140E80420
// Passes the owner's id to its manager when the id is set and its table entry is live.
void sub_0000000140E80420(Owner_140E80420* pOwner)
{
    int nId = pOwner->nId;
    if (nId >= 0)
        NotifyOne_140E80420(pOwner->pManager, nId);
}
