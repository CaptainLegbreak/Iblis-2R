unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0

struct Key_140776040
{
    const void* pData;              // 0x00
    unsigned int nLength;           // 0x08
};
struct Entry_140776040 { char unk[0x10]; };
struct Pool_140776040
{
    char unk0x00[0x18];
    Entry_140776040** ppPages;      // 0x18
};
struct Table_140776040
{
    int* pSlots;                    // 0x00
    unsigned int nCapacity;         // 0x08
};
extern Pool_140776040* g_0000000141CF8E20;  // 0x141CF8E20
extern int g_0000000141C49094;      // 0x141C49094
extern int g_0000000141C48F60;      // 0x0000000141C48F60
extern int g_0000000141C49090;      // 0x141C49090
bool sub_0000000140774F60(Entry_140776040* pEntry, Key_140776040* pKey); // 0x140774F60

// 0x140776040
int* sub_0000000140776040(Table_140776040* pTable, Key_140776040* pKey)
{
    unsigned int nCapacity = pTable->nCapacity;
    if (nCapacity) {
        unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = sub_00000001407762A0(pKey->pData, pKey->nLength, pKey->nLength) & nMask;
        int* pSlots = pTable->pSlots;
        Pool_140776040* pPool = g_0000000141CF8E20;
        int nDeleted = g_0000000141C49094;
        for (unsigned int nProbe = 0;;) {
            int nValue = pSlots[nSlot];
            if (nValue < 0) {
                if (nValue != nDeleted)
                    break;
            } else {
                unsigned long long nIndex = static_cast<unsigned int>(nValue);
                if (sub_0000000140774F60(&pPool->ppPages[nIndex >> 7][nIndex & 0x7F], pKey)) {
                    if (nSlot != static_cast<unsigned int>(g_0000000141C48F60))
                        return &pSlots[nSlot];
                    break;
                }
            }
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
    }
    return &g_0000000141C49090;
}
