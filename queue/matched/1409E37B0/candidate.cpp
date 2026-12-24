// 0x00000001409E37B0  move the pending adds that use a resource over to the pending removes (replacing a remove
// for the same slot), newest first, each taken out by swapping in the last add
struct Slot_1409E3600
{
    void* pView;                            // 0x00
    void* pResource;                        // 0x08
};

struct Pending_1409E3600
{
    Slot_1409E3600 tSlot;                   // 0x00
    unsigned int nSlot;                     // 0x10
};

bool sub_00000001409E82D0(const Slot_1409E3600* pSlot, void* pResource); // 0x00000001409E82D0

inline Pending_1409E3600* FindPending_1409E3600(Pending_1409E3600* pFirst, Pending_1409E3600* pLast, unsigned int nSlot)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->nSlot == nSlot)
            break;
    return pFirst;
}

struct Binder_1409E3600
{
    char aUnknown0[0x1800];                 // 0x0000
    Pending_1409E3600* pAdded;              // 0x1800
    Pending_1409E3600* pRemoved;            // 0x1808
    unsigned int nAdded;                    // 0x1810
    unsigned int nRemoved;                  // 0x1814

    void sub_00000001409E37B0(void* pResource);
};

// 0x00000001409E37B0
void Binder_1409E3600::sub_00000001409E37B0(void* pResource)
{
    for (unsigned long long i = nAdded; i != 0; --i)
    {
        Pending_1409E3600* pAdd = &pAdded[i - 1];
        if (!sub_00000001409E82D0(&pAdd->tSlot, pResource))
            continue;
        Pending_1409E3600* pRemovedEnd = pRemoved + nRemoved;
        Pending_1409E3600* pFound = FindPending_1409E3600(pRemoved, pRemovedEnd, pAdd->nSlot);
        if (pFound == pRemovedEnd)
        {
            *pRemovedEnd = *pAdd;
            ++nRemoved;
        }
        else
            *pFound = *pAdd;
        *pAdd = pAdded[nAdded - 1];
        --nAdded;
    }
}
