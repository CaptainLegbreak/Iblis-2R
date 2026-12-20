// Spatial hash set insert: hashes a three-int key (x*73856093 ^ y*19349669 ^ z*83492791), probes quadratically
// from that slot for the key or a free slot (state < 0), stores the entry in a free slot and counts it, and
// returns the slot's index.

struct Entry_141079440
{
    int aKey[3];   // 0x00
    int nState;    // 0x0C (negative: free)
};

inline bool Equal_141079440(const int* pA, const int* pB)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (pA[i] != pB[i])
            return false;
    }
    return true;
}

struct Slot_141079440
{
    int nIndex;
    Slot_141079440(int nSlot) : nIndex(nSlot) {}
};

struct HashSet_141079440
{
    Entry_141079440* pEntries;   // 0x00
    int nCapacity;               // 0x08
    int nCount;                  // 0x0C

    Slot_141079440 Insert(const Entry_141079440* pEntry);
};

// 0x0000000141079440
Slot_141079440 HashSet_141079440::Insert(const Entry_141079440* pEntry)
{
    unsigned int nMask = nCapacity - 1;
    unsigned int nSlot = (pEntry->aKey[0] * 73856093 ^ pEntry->aKey[1] * 19349669 ^ pEntry->aKey[2] * 83492791) & nMask;
    int nStep = 0;
    for (;;)
    {
        Entry_141079440* pSlot = &pEntries[nSlot];
        if (pSlot->nState < 0)
        {
            pEntries[nSlot] = *pEntry;
            ++nCount;
            break;
        }
        if (Equal_141079440(pSlot->aKey, pEntry->aKey))
            break;
        ++nStep;
        nSlot = (nSlot + nStep) & nMask;
    }
    return Slot_141079440(nSlot);
}
