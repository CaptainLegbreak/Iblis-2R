// Client sound: stops every playing link whose sound is not flagged 0x10 in Sounds.txt (taken from its linked record when
// linking is on) and whose 0x14064DB40 check passes: a link whose channel has a target with flag 8 is closed as
// 0x1401AD190 does; every such link's unit is then set to state 2 and detached.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Link_14010D650;
struct Target_14064DB40;

struct Guarded_14064DB40
{
    _RTL_SRWLOCK tOuter;                    // 0x00
    _RTL_SRWLOCK tInner;                    // 0x08
    Target_14064DB40* pTarget;              // 0x10
    char pad18[0x60 - 0x18];
    unsigned char nFlags;                   // 0x60
};

#pragma pack(push, 1)
struct Unit_14010D650
{
    char pad00[0x04];
    int nSound;                 // 0x04
    char pad08[0x34 - 0x08];
    Link_14010D650* pLink;      // 0x34
    int nState;                 // 0x3C
    char pad40[0x12];
    int n52;                    // 0x52
};

struct Link_14010D650
{
    Guarded_14064DB40* p00;     // 0x00
    char pad08[0xC];
    Unit_14010D650* pUnit;      // 0x14
    char pad1C[0x34 - 0x1C];
};

struct Record_1400AB780
{
    char unk0x00[0xB0];
    unsigned char nFlagsB0;                 // 0xB0
    char unk0xB1[0xBB - 0xB1];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

struct Owner_14064DB40
{
    Guarded_14064DB40* pGuarded;            // 0x00

    bool sub_000000014064DB40();   // 0x000000014064DB40
};

int sub_000000014064E080(Link_14010D650* pLink);   // 0x000000014064E080
void sub_000000014064C150(Link_14010D650* pLink);   // 0x000000014064C150

extern Link_14010D650* g_00000001419EBAE0;   // 0x00000001419EBAE0
// iblis: differs this is the data pointer of that array, typed with the 0x34-byte links this loop walks
extern unsigned long long g_00000001419EBAE8;   // 0x00000001419EBAE8
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

inline Record_1400AB780* GetSoundRecord(int nIndex)
{
    int nRecords = g_0000000141E14C70->nRecords;
    if (!nRecords)
        return nullptr;

    Record_1400AB780* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &g_0000000141E14C70->pRecords[nIndex];
        if ((*(char*)&g_0000000141D6826A))
        {
            int nLinked = pRecord->nLinked;
            if (nLinked > 0 && nLinked < nRecords)
                pRecord = &g_0000000141E14C70->pRecords[nLinked];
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

inline bool IsLooping(Guarded_14064DB40* pGuarded)
{
    ExclusiveLock tOuter(&pGuarded->tOuter);
    ExclusiveLock tInner(&pGuarded->tInner);
    return pGuarded->pTarget && (pGuarded->nFlags & 8);
}

inline void DetachLink(Link_14010D650* pLink)
{
    if (pLink->pUnit)
    {
        pLink->pUnit->nState = 2;
        pLink->pUnit->pLink = 0;
        pLink->pUnit = 0;
    }
}

inline void CloseLink(Link_14010D650* pLink)
{
    if (pLink->p00)
    {
        if (pLink->pUnit)
            pLink->pUnit->n52 = sub_000000014064E080(pLink);
        sub_000000014064C150(pLink);
    }
    DetachLink(pLink);
}

// 0x00000001401AD8F0
void sub_00000001401AD8F0()
{
    for (unsigned long long i = 0; i < g_00000001419EBAE8; ++i)
    {
        Link_14010D650* pLink = &g_00000001419EBAE0[i];
        if (!pLink->pUnit)
            continue;
        if (GetSoundRecord(pLink->pUnit->nSound)->nFlagsB0 & 0x10)
            continue;
        if (((Owner_14064DB40*)pLink)->sub_000000014064DB40())
            continue;
        if (pLink->p00 && IsLooping(pLink->p00))
            CloseLink(pLink);
        DetachLink(pLink);
    }
}
