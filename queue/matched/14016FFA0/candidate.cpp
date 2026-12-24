// Client sound: stops every playing link whose sound is not flagged 0x10 in Sounds.txt (taken from its linked record when
// linking is on) and whose 0x1405DE220 check passes: a link whose channel has a target with flag 8 is closed as
// 0x14016F840 does; every such link's unit is then set to state 2 and detached.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Link_1400EE290;
struct Target_1405DE220;

struct Guarded_1405DE220
{
    _RTL_SRWLOCK tOuter;                    // 0x00
    _RTL_SRWLOCK tInner;                    // 0x08
    Target_1405DE220* pTarget;              // 0x10
    char pad18[0x60 - 0x18];
    unsigned char nFlags;                   // 0x60
};

#pragma pack(push, 1)
struct Unit_1400EE290
{
    char pad00[0x04];
    int nSound;                 // 0x04
    char pad08[0x34 - 0x08];
    Link_1400EE290* pLink;      // 0x34
    int nState;                 // 0x3C
    char pad40[0x12];
    int n52;                    // 0x52
};

struct Link_1400EE290
{
    Guarded_1405DE220* p00;     // 0x00
    char pad08[0xC];
    Unit_1400EE290* pUnit;      // 0x14
    char pad1C[0x34 - 0x1C];
};

struct Record_14009AA00
{
    char unk0x00[0xB0];
    unsigned char nFlagsB0;                 // 0xB0
    char unk0xB1[0xBB - 0xB1];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char unk0x00[0x4E0];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

struct Owner_1405DE220
{
    Guarded_1405DE220* pGuarded;            // 0x00

    bool sub_00000001405DE220();   // 0x00000001405DE220
};

int sub_00000001405DE760(Link_1400EE290* pLink);   // 0x00000001405DE760
void sub_00000001405DC830(Link_1400EE290* pLink);   // 0x00000001405DC830

extern Link_1400EE290* g_00000001418FCA70;   // 0x00000001418FCA70
// iblis: differs this is the data pointer of that array, typed with the 0x34-byte links this loop walks
extern unsigned long long g_00000001418FCA78;   // 0x00000001418FCA78
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046

inline Record_14009AA00* GetSoundRecord(int nIndex)
{
    int nRecords = g_0000000141D259F0->nRecords;
    if (!nRecords)
        return nullptr;

    Record_14009AA00* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &g_0000000141D259F0->pRecords[nIndex];
        if ((*(char*)&g_0000000141C79046))
        {
            int nLinked = pRecord->nLinked;
            if (nLinked > 0 && nLinked < nRecords)
                pRecord = &g_0000000141D259F0->pRecords[nLinked];
        }
    }
    else
    {
        pRecord = nullptr;
    }
    return pRecord;
}

struct ExclusiveLock
{
    _RTL_SRWLOCK* pLock;

    explicit ExclusiveLock(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    ~ExclusiveLock() { ReleaseSRWLockExclusive(pLock); }
};

inline bool IsLooping(Guarded_1405DE220* pGuarded)
{
    ExclusiveLock tOuter(&pGuarded->tOuter);
    ExclusiveLock tInner(&pGuarded->tInner);
    return pGuarded->pTarget && (pGuarded->nFlags & 8);
}

inline void DetachLink(Link_1400EE290* pLink)
{
    if (pLink->pUnit)
    {
        pLink->pUnit->nState = 2;
        pLink->pUnit->pLink = 0;
        pLink->pUnit = 0;
    }
}

inline void CloseLink(Link_1400EE290* pLink)
{
    if (pLink->p00)
    {
        if (pLink->pUnit)
            pLink->pUnit->n52 = sub_00000001405DE760(pLink);
        sub_00000001405DC830(pLink);
    }
    DetachLink(pLink);
}

// 0x000000014016FFA0
void sub_000000014016FFA0()
{
    for (unsigned long long i = 0; i < g_00000001418FCA78; ++i)
    {
        Link_1400EE290* pLink = &g_00000001418FCA70[i];
        if (!pLink->pUnit)
            continue;
        if (GetSoundRecord(pLink->pUnit->nSound)->nFlagsB0 & 0x10)
            continue;
        if (((Owner_1405DE220*)pLink)->sub_00000001405DE220())
            continue;
        if (pLink->p00 && IsLooping(pLink->p00))
            CloseLink(pLink);
        DetachLink(pLink);
    }
}
