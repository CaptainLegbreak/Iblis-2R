// Looks up an entry by handle: the handle's bits 8 to 19 pick a block from the owner's block table and its low byte
// the slot in that block; an empty slot (all 20 index bits set) or a missing block gives null.
struct Entry_1401AF600 { char aData[0x250]; };

union Slot_1401AF600
{
    struct
    {
        unsigned int nIndex : 20;
        unsigned int nExtra : 12;
    } tBits;
    unsigned int nRaw;
};

struct Owner_1401AF600
{
    char pad00[0x8];
    Slot_1401AF600** pBlocksBegin;      // 0x08
    Slot_1401AF600** pBlocksEnd;        // 0x10
    char pad18[0x38 - 0x18];
    Entry_1401AF600* pEntries;          // 0x38
};

Owner_1401AF600* sub_00000001401B19B0(void* pContext);   // 0x00000001401B19B0

// 0x00000001401AF600
Entry_1401AF600* sub_00000001401AF600(void* pContext, unsigned int nHandle)
{
    Owner_1401AF600* pOwner = sub_00000001401B19B0(pContext);
    unsigned long long nBlock = (nHandle >> 8) & 0xFFF;
    Slot_1401AF600** pBlocks = pOwner->pBlocksBegin;
    if (nBlock < (unsigned long long)(pOwner->pBlocksEnd - pBlocks))
    {
        Slot_1401AF600* pBlock = pBlocks[nBlock];
        if (pBlock)
        {
            unsigned long long nSlot = (unsigned char)nHandle;
            if (pBlock[nSlot].tBits.nIndex != 0xFFFFF)
                return &pOwner->pEntries[pBlock[nSlot].nRaw];
        }
    }
    return nullptr;
}
