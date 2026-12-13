// Looks up an entry by handle: the handle's bits 8 to 19 pick a page from the owner's page table and its low byte
// the slot in that page; a missing page or an empty slot (all 20 index bits set) gives null.
struct Entry_14054C140 { char aData[0x60]; };

struct Owner_14054C140
{
    char pad00[0x8];
    volatile unsigned int** ppFirst;    // 0x08
    volatile unsigned int** ppLast;     // 0x10
    char pad18[0x38 - 0x18];
    Entry_14054C140* pEntries;          // 0x38
};

Owner_14054C140* sub_0000000140580220(void* pContext);   // 0x0000000140580220

// 0x000000014054C140
Entry_14054C140* sub_000000014054C140(void* pContext, unsigned int nHandle)
{
    Owner_14054C140* pOwner = sub_0000000140580220(pContext);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    volatile unsigned int** ppFirst = pOwner->ppFirst;
    if (nPage < (unsigned long long)(pOwner->ppLast - ppFirst))
    {
        volatile unsigned int* pSlots = ppFirst[nPage];
        if (pSlots && (pSlots[(unsigned char)nHandle] & 0xFFFFF) != 0xFFFFF)
            return &pOwner->pEntries[pSlots[(unsigned char)nHandle]];
    }
    return nullptr;
}
