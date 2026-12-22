struct sub_000000014078FDB0_Slot
{
    char pad0[0x20];
    void* pObject;
    int nNextFree;
    int nA;
    int nB;
    int nC;
    char pad38[8];
};

struct sub_000000014078FDB0_Pool
{
    sub_000000014078FDB0_Slot* pSlots;
    int nCapacity;
    int nUsed;
    int nFreeHead;
};

// Returns a slot to the free list.
// 0x000000014078FDB0
void sub_000000014078FDB0(sub_000000014078FDB0_Pool* pPool, int nIndex)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        if (nIndex < 0 || pPool->nCapacity <= nIndex || pPool->nUsed == 0)
            return;
        pPool->pSlots[nIndex].nNextFree = pPool->nFreeHead;
        pPool->pSlots[nIndex].nA = 0x69F6BC7;
        pPool->pSlots[nIndex].nB = 0x69F6BC7;
        pPool->pSlots[nIndex].nC = -1;
        pPool->pSlots[nIndex].pObject = 0;
        pPool->nUsed--;
        pPool->nFreeHead = nIndex;
    }();
}
