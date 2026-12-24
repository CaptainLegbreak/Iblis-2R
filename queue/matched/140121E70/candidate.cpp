#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xA3];
    int nBlock[6];                          // 0xA3
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};

struct Entry_1405A1630
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
    char aUnk14[0x3C - 0x14];
    int nState;                                // 0x3C
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char unk0x00[0x4E0];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

struct Settings_077F30
{
    char unk0x00[0x14];
    int nTick;                              // 0x14
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;   // 0x0000000141D23068
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_0000000141DEAC94;   // 0x0000000141DEAC94
extern int g_0000000141DDF120;   // 0x0000000141DDF120
extern int g_0000000141DEACBC;   // 0x0000000141DEACBC

// The hint that is shown for a time, field by field.
extern int g_nTimedHintArgG;   // 0x0000000141DEAC98
extern int g_nTimedHintSoundId;   // 0x0000000141DEAC9C
extern int g_nTimedHintEndTickA;   // 0x0000000141DEACA8
extern int g_nTimedHintEndTickF;   // 0x0000000141DEACAC
extern int g_bTimedHintActive2;   // 0x0000000141DEACB0
extern int g_nTimedHintArgE;   // 0x0000000141DEACB4
extern int g_bTimedHintActive;   // 0x0000000141DEACC8
extern int g_nTimedHintEndTickC;   // 0x0000000141DEACCC

void* sub_00000001400EE5D0();   // 0x00000001400EE5D0
void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

struct HashNode_14009C180
{
    HashNode_14009C180* pNext;              // 0x00
    int nKey;                               // 0x08
    int nValue;                             // 0x0C
};

struct HashTable_14009C180
{
    unsigned long long nBuckets;            // 0x00
    HashNode_14009C180** ppBuckets;         // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_14009C180* Find(int nKey) const
    {
        if (!ppBuckets)
            return 0;
        HashNode_14009C180** ppSlot = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (HashNode_14009C180* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern HashTable_14009C180 g_00000001418E5C50;   // 0x00000001418E5C50

// The verified body, kept here so the compiler sees which registers it leaves alone, as the original's whole-program
// build did.
// 0x000000014009C0F0
static __declspec(noinline) bool sub_000000014009C0F0(int nKey)
{
    return g_00000001418E5C50.Find(nKey) != 0;
}

// The verified body, for the same reason.
// 0x000000014009C180
static __declspec(noinline) void sub_000000014009C180(void* pUnused, int nValue)
{
    if (HashNode_14009C180* pNode = g_00000001418E5C50.Find(g_0000000141DEAC94))
        pNode->nValue = nValue;
}

inline Record_14009AA00* SOUNDHDR_GetSoundRecord(DataTables_14009AA00* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_14009AA00* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141C79046))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

inline bool SOUNDINST_IsTypeOneSound(void* pKey)
{
    Entry_1405A1630** pp = g_0000000141D23060;
    Entry_1405A1630** ppEnd = pp + g_0000000141D23068;
    for (; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (pEntry->pKey == pKey)
            return pEntry->nState == 1;
    }
    return false;
}

inline void SOUNDINST_StopSongs()
{
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (sub_000000014009C0F0(pEntry->nRecord))
            StopEntry(pEntry);
    }
}

// ITEM_ShowTimedHint (Iblis-Codex): notes where the current song stopped, stops the songs and sets up a hint that ends
// after the given delays.
// 0x0000000140121E70
void sub_0000000140121E70(int nSoundId, int nDelayA, int nDelayC, unsigned int nIndex, int nArgE, int nDelayF, int nArgG)
{
    if (g_0000000141DEAC94)
    {
        Record_14009AA00* pRecord = SOUNDHDR_GetSoundRecord(g_0000000141D259F0, g_0000000141DEAC94);
        void* pSound = sub_00000001400EE5D0();
        if (pSound && SOUNDINST_IsTypeOneSound(pSound))
        {
            const int nValue = nIndex > 0 ? pRecord->nBlock[nIndex - 1] : 0;
            sub_000000014009C180(nullptr, nValue);
            g_0000000141DEACBC = g_0000000141DDF120;
        }
    }
    SOUNDINST_StopSongs();
    const int nTick = g_0000000141D22448->nTick;
    g_bTimedHintActive = 1;
    g_nTimedHintSoundId = nSoundId;
    g_nTimedHintEndTickA = nTick + nDelayA;
    g_bTimedHintActive2 = 1;
    g_nTimedHintArgE = nArgE;
    g_nTimedHintEndTickF = nTick + nDelayF;
    g_nTimedHintArgG = nArgG;
    g_nTimedHintEndTickC = nTick + nDelayC;
}
