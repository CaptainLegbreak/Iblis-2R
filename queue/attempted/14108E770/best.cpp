unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
bool sub_00000001407E5650(void* pFirst, void* pSecond);   // 0x00000001407E5650

struct Shared_0000000140614050
{
    char unk0x00[0x10];
    int nInfo;                      // 0x10: bit 31 heap, low 30 bits length
    char unk0x14[0x0C];
    union {
        char* pHeap;
        char aText[8];
    };                              // 0x20
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared); // 0x000000014061D0E0

struct Slot_14108E770
{
    SharedRef_0000000140614050 tKey;    // 0x00
    int nValue;                         // 0x08 (negative: empty)
    int nPad;
};
struct Table_14108E770
{
    Slot_14108E770* pSlots;             // 0x00
    unsigned int nCapacity;             // 0x08
    unsigned int nCount;                // 0x0C
};
struct Entry_14108E770
{
    Shared_0000000140614050* pKey;      // 0x00
    int nValue;                         // 0x08
};
struct Position_14108E770 { unsigned int nSlot; };

// 0x14108E770
Position_14108E770* sub_000000014108E770(Table_14108E770* pTable, Position_14108E770* pResult, Entry_14108E770* pEntry)
{
    Shared_0000000140614050* pKey = pEntry->pKey;
    const char* pText;
    unsigned int nLength;
    if (pKey) {
        nLength = pKey->nInfo & 0x3FFFFFFF;
        pText = pKey->nInfo < 0 ? pKey->pHeap : pKey->aText;
    } else {
        pText = nullptr;
        nLength = 0;
    }
    unsigned int nMask = pTable->nCapacity - 1;
    unsigned int nSlot = sub_00000001407E73C0(pText, nLength, nLength) & nMask;
    unsigned int nProbe = 0;
    for (;;) {
        Slot_14108E770* pSlots = pTable->pSlots;
        if (pSlots[nSlot].nValue < 0) {
            Slot_14108E770* pSlot = &pSlots[nSlot];
            sub_000000014061D0E0(&pSlot->tKey, pEntry->pKey);
            pSlot->nValue = pEntry->nValue;
            ++pTable->nCount;
            break;
        }
        if (sub_00000001407E5650(pEntry, &pSlots[nSlot]))
            break;
        ++nProbe;
        nSlot = (nSlot + nProbe) & nMask;
    }
    pResult->nSlot = nSlot;
    return pResult;
}
