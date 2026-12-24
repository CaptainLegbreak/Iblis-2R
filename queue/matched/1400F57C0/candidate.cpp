struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140C6D100_Link* pNext;
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

// Unlinks and frees the type-7 link for this unit id, if there is one.
// 0x00000001400F57C0
void sub_00000001400F57C0(unsigned int dwUnitId)
{
    sub_0000000140C6D100_Link* pPrevious = 0;
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext)
    {
        if (pLink->nType == 7 && pLink->dwUnitId == dwUnitId)
        {
            if (pPrevious)
            {
                pPrevious->pNext = pLink->pNext;
            }
            else
            {
                g_0000000141DEAAD0 = pLink->pNext;
            }
            sub_0000000140B3AC60()->Free(pLink);
            return;
        }
        pPrevious = pLink;
    }
}
