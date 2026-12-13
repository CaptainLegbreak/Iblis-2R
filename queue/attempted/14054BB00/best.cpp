// Looks up an entry by handle: the handle's bits 8 to 19 pick a page from the owner's page table and its low byte
// the slot in that page; a missing page or an empty slot (all 20 index bits set) gives null.
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct Entry_14054BB00 { char aData[0x30]; };

struct Owner_14054BB00
{
    char pad00[0x8];
    int** ppFirst;                      // 0x08
    int** ppLast;                       // 0x10
    char pad18[0x38 - 0x18];
    Entry_14054BB00* pEntries;          // 0x38

    int* GetSlot(unsigned int nHandle)
    {
        unsigned long long nPage = (nHandle >> 8) & 0xFFF;
        if (nPage >= (unsigned long long)(ppLast - ppFirst))
            return nullptr;
        int* pSlots = ppFirst[nPage];
        if (!pSlots)
            return nullptr;
        return &pSlots[nHandle & 0xFF];
    }
};

Owner_14054BB00* sub_0000000140548960(void* pContext);   // 0x0000000140548960

// 0x000000014054BB00
Entry_14054BB00* sub_000000014054BB00(void* pContext, unsigned int nHandle)
{
    Owner_14054BB00* pOwner = sub_0000000140548960(pContext);
    int* pSlot = pOwner->GetSlot(nHandle);
    if (!pSlot || (__iso_volatile_load32(pSlot) & 0xFFFFF) == 0xFFFFF)
        return nullptr;
    return &pOwner->pEntries[(unsigned int)__iso_volatile_load32(pSlot)];
}
