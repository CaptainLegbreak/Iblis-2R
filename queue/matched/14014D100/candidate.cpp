#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xA3];
    int nBlock[6];                          // 0xA3
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};

struct Entry_140610610
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
    char aUnk14[0x3C - 0x14];
    int nState;                                // 0x3C
};
#pragma pack(pop)

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

struct Settings_077F30
{
    char unk0x00[0x14];
    int nTick;                              // 0x14
};

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;   // 0x0000000141E122A8
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_0000000141ED9F34;   // 0x0000000141ED9F34
extern int g_0000000141ECE2F8;   // 0x0000000141ECE2F8
extern int g_0000000141ED9F5C;   // 0x0000000141ED9F5C

// The hint that is shown for a time, field by field.
extern int g_nTimedHintArgG;   // 0x0000000141ED9F38
extern int g_nTimedHintSoundId;   // 0x0000000141ED9F3C
extern int g_nTimedHintEndTickA;   // 0x0000000141ED9F48
extern int g_nTimedHintEndTickF;   // 0x0000000141ED9F4C
extern int g_bTimedHintActive2;   // 0x0000000141ED9F50
extern int g_nTimedHintArgE;   // 0x0000000141ED9F54
extern int g_bTimedHintActive;   // 0x0000000141ED9F68
extern int g_nTimedHintEndTickC;   // 0x0000000141ED9F6C

void* sub_000000014010D990();   // 0x000000014010D990
void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0

struct HashNode_1400ACF00
{
    HashNode_1400ACF00* pNext;              // 0x00
    int nKey;                               // 0x08
    int nValue;                             // 0x0C
};

struct HashTable_1400ACF00
{
    unsigned long long nBuckets;            // 0x00
    HashNode_1400ACF00** ppBuckets;         // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_1400ACF00* Find(int nKey) const
    {
        if (!ppBuckets)
            return 0;
        HashNode_1400ACF00** ppSlot = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (HashNode_1400ACF00* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern HashTable_1400ACF00 g_00000001419D4C30;   // 0x00000001419D4C30

// The verified body, kept here so the compiler sees which registers it leaves alone, as the original's whole-program
// build did.
// 0x00000001400ACE70
static __declspec(noinline) bool sub_00000001400ACE70(int nKey)
{
    return g_00000001419D4C30.Find(nKey) != 0;
}

// The verified body, for the same reason.
// 0x00000001400ACF00
static __declspec(noinline) void sub_00000001400ACF00(void* pUnused, int nValue)
{
    if (HashNode_1400ACF00* pNode = g_00000001419D4C30.Find(g_0000000141ED9F34))
        pNode->nValue = nValue;
}

inline Record_1400AB780* SOUNDHDR_GetSoundRecord(DataTables_1400AB780* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_1400AB780* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141D6826A))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

inline bool SOUNDINST_IsTypeOneSound(void* pKey)
{
    Entry_140610610** pp = g_0000000141E122A0;
    Entry_140610610** ppEnd = pp + g_0000000141E122A8;
    for (; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        if (pEntry->pKey == pKey)
            return pEntry->nState == 1;
    }
    return false;
}

inline void SOUNDINST_StopSongs()
{
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        if (sub_00000001400ACE70(pEntry->nRecord))
            StopEntry(pEntry);
    }
}

// ITEM_ShowTimedHint (Iblis-Codex): notes where the current song stopped, stops the songs and sets up a hint that ends
// after the given delays.
// 0x000000014014D100
void sub_000000014014D100(int nSoundId, int nDelayA, int nDelayC, unsigned int nIndex, int nArgE, int nDelayF, int nArgG)
{
    if (g_0000000141ED9F34)
    {
        Record_1400AB780* pRecord = SOUNDHDR_GetSoundRecord(g_0000000141E14C70, g_0000000141ED9F34);
        void* pSound = sub_000000014010D990();
        if (pSound && SOUNDINST_IsTypeOneSound(pSound))
        {
            const int nValue = nIndex > 0 ? pRecord->nBlock[nIndex - 1] : 0;
            sub_00000001400ACF00(nullptr, nValue);
            g_0000000141ED9F5C = g_0000000141ECE2F8;
        }
    }
    SOUNDINST_StopSongs();
    const int nTick = g_0000000141E11688->nTick;
    g_bTimedHintActive = 1;
    g_nTimedHintSoundId = nSoundId;
    g_nTimedHintEndTickA = nTick + nDelayA;
    g_bTimedHintActive2 = 1;
    g_nTimedHintArgE = nArgE;
    g_nTimedHintEndTickF = nTick + nDelayF;
    g_nTimedHintArgG = nArgG;
    g_nTimedHintEndTickC = nTick + nDelayC;
}
