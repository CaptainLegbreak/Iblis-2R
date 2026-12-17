// Merges another description into this one: appends its entries (reserving room first), copies the values its flags
// set, then merges the shared settings block.
inline void* operator new(unsigned long long nSize, void* pWhere) noexcept { return pWhere; }

struct Pair_1407EED70
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};
struct Settings_1407EED70
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_1407EED70 tPair08;     // 0x08
    Pair_1407EED70 tPair18;     // 0x18
    Pair_1407EED70 tPair28;     // 0x28
    Pair_1407EED70 tPair38;     // 0x38
    char pad48[0x8];
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
};
void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

struct Array_140816520
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

struct Entry_140F072E0
{
    void* pKey;                             // 0x00
    int nValue;                             // 0x08
};

struct Other_140F072E0
{
    Settings_1407EED70 tSettings;           // 0x00
    char pad60[0x68 - 0x60];
    int n68;                                // 0x68
    int n6C;                                // 0x6C
    int n70;                                // 0x70
    char pad74[0x78 - 0x74];
    Entry_140F072E0* pEntries;              // 0x78
    unsigned int nEntries;                  // 0x80
};

struct Desc_140F072E0
{
    char pad00[0x40];
    Settings_1407EED70 tSettings;           // 0x40
    char padA0[0xA8 - 0xA0];
    int nA8;                                // 0xA8
    int nAC;                                // 0xAC
    int nB0;                                // 0xB0
    char padB4[0xB8 - 0xB4];
    Array_140816520 tEntries;               // 0xB8

    void PushBack(const Entry_140F072E0& tEntry)
    {
        unsigned int nSize = tEntries.nSize;
        if (nSize >= tEntries.nCapacity)
        {
            unsigned int nNeeded = nSize + 1;
            unsigned int nNew = nNeeded + 8 + (nNeeded ? nNeeded / 2 : 0);
            if (nNew < nNeeded || !sub_0000000140816520(&tEntries, nNew))
                return;
        }
        tEntries.nSize = nSize + 1;
        new (&static_cast<Entry_140F072E0*>(tEntries.pData)[nSize]) Entry_140F072E0(tEntry);
    }
};

// 0x0000000140F072E0
Desc_140F072E0* sub_0000000140F072E0(Desc_140F072E0* pThis, const Other_140F072E0* pOther)
{
    unsigned int nCount = pOther->nEntries;
    if (nCount)
    {
        unsigned int nTotal = pThis->tEntries.nSize + nCount;
        if (nTotal > pThis->tEntries.nCapacity)
            sub_0000000140816520(&pThis->tEntries, nTotal);
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry_140F072E0 tEntry;
            tEntry.pKey = pOther->pEntries[i].pKey;
            tEntry.nValue = pOther->pEntries[i].nValue;
            pThis->PushBack(tEntry);
        }
    }
    if (pOther->tSettings.nFlags & 4)
        pThis->nB0 = pOther->n70;
    if (pOther->tSettings.nFlags & 1)
        pThis->nA8 = pOther->n68;
    if (pOther->tSettings.nFlags & 2)
        pThis->nAC = pOther->n6C;
    sub_00000001407EED70(&pThis->tSettings, &pOther->tSettings);
    return pThis;
}
