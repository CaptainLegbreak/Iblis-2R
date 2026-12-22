// 0x0000000140A564A0  move the pending adds that use a resource over to the pending removes (replacing a remove
// for the same slot), newest first, each taken out by swapping in the last add
struct Slot_140A562F0
{
    void* pView;                            // 0x00
    void* pResource;                        // 0x08
};

struct Pending_140A562F0
{
    Slot_140A562F0 tSlot;                   // 0x00
    unsigned int nSlot;                     // 0x10
};

bool sub_0000000140A5AFC0(const Slot_140A562F0* pSlot, void* pResource); // 0x0000000140A5AFC0

inline Pending_140A562F0* FindPending_140A562F0(Pending_140A562F0* pFirst, Pending_140A562F0* pLast, unsigned int nSlot)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->nSlot == nSlot)
            break;
    return pFirst;
}

struct Binder_140A562F0
{
    char aUnknown0[0x1800];                 // 0x0000
    Pending_140A562F0* pAdded;              // 0x1800
    Pending_140A562F0* pRemoved;            // 0x1808
    unsigned int nAdded;                    // 0x1810
    unsigned int nRemoved;                  // 0x1814

    void sub_0000000140A564A0(void* pResource);
};

// 0x0000000140A564A0
void Binder_140A562F0::sub_0000000140A564A0(void* pResource)
{
    for (unsigned long long i = nAdded; i != 0; --i)
    {
        Pending_140A562F0* pAdd = &pAdded[i - 1];
        if (!sub_0000000140A5AFC0(&pAdd->tSlot, pResource))
            continue;
        Pending_140A562F0* pRemovedEnd = pRemoved + nRemoved;
        Pending_140A562F0* pFound = FindPending_140A562F0(pRemoved, pRemovedEnd, pAdd->nSlot);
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
