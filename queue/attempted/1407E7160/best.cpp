unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0

struct Key_1407E7160
{
    const void* pData;              // 0x00
    unsigned int nLength;           // 0x08
};
struct Entry_1407E7160 { char unk[0x10]; };
struct Pool_1407E7160
{
    char unk0x00[0x18];
    Entry_1407E7160** ppPages;      // 0x18
};
struct Table_1407E7160
{
    int* pSlots;                    // 0x00
    unsigned int nCapacity;         // 0x08
};
extern Pool_1407E7160* g_0000000141DE8030;  // 0x141DE8030
extern int g_0000000141D38274;      // 0x141D38274
extern int g_0000000141D38140;      // 0x0000000141D38140
extern int g_0000000141D38270;      // 0x141D38270
bool sub_00000001407E6080(Entry_1407E7160* pEntry, Key_1407E7160* pKey); // 0x1407E6080

// 0x1407E7160
int* sub_00000001407E7160(Table_1407E7160* pTable, Key_1407E7160* pKey)
{
    unsigned int nCapacity = pTable->nCapacity;
    if (nCapacity) {
        unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = sub_00000001407E73C0(pKey->pData, pKey->nLength, pKey->nLength) & nMask;
        int* pSlots = pTable->pSlots;
        Pool_1407E7160* pPool = g_0000000141DE8030;
        int nDeleted = g_0000000141D38274;
        for (unsigned int nProbe = 0;;) {
            int nValue = pSlots[nSlot];
            if (nValue < 0) {
                if (nValue != nDeleted)
                    break;
            } else {
                unsigned long long nIndex = static_cast<unsigned int>(nValue);
                if (sub_00000001407E6080(&pPool->ppPages[nIndex >> 7][nIndex & 0x7F], pKey)) {
                    if (nSlot != static_cast<unsigned int>(g_0000000141D38140))
                        return &pSlots[nSlot];
                    break;
                }
            }
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
    }
    return &g_0000000141D38270;
}
