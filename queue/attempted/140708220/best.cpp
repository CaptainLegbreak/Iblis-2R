struct Slot_140708220
{
    unsigned int nIndex : 20;
    unsigned int nTag : 12;
};

struct Table_140708220
{
    char _unk0x00[0x08];
    Slot_140708220** ppPagesBegin;            // 0x08
    Slot_140708220** ppPagesEnd;              // 0x10
    char _unk0x18[0x38 - 0x18];
    unsigned int* pEntries;                 // 0x38
};

Table_140708220* sub_00000001406F7CF0(void* pOwner);   // 0x00000001406F7CF0

// Looks an id up in a two-level table: bits 8..19 pick a page, the low byte picks a slot. A slot whose low 20 bits
// are all set is empty.
// 0x0000000140708220
unsigned int* sub_0000000140708220(void* pOwner, unsigned int nId)
{
    Table_140708220* pTable = sub_00000001406F7CF0(pOwner);
    unsigned long long nPage = (nId >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->ppPagesEnd - pTable->ppPagesBegin))
    {
        Slot_140708220* pPage = pTable->ppPagesBegin[nPage];
        if (pPage)
        {
            unsigned long long nSlot = (unsigned char)nId;
            if (pPage[nSlot].nIndex != 0xFFFFF)
                return &pTable->pEntries[*reinterpret_cast<unsigned int*>(&pPage[nSlot])];
        }
    }
    return nullptr;
}
