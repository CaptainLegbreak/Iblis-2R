typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK* pLock);

struct Query_1408D1460
{
    unsigned int nA;            // 0x00
    unsigned int nB;            // 0x04
    unsigned int nC;            // 0x08
    unsigned int nD;            // 0x0C
    unsigned int nE;            // 0x10
    unsigned int nF;            // 0x14
    unsigned int nG;            // 0x18
};

struct Sub_1408D1460
{
    unsigned int nE;            // 0x00
    unsigned int nF;            // 0x04
    unsigned int nG;            // 0x08
    char pad0C[0x70 - 0x0C];
};

struct Record_1408D1460
{
    int bUsed;                  // 0x00
    char pad04[4];
    unsigned int nA;            // 0x08
    char pad0C[4];
    unsigned int nE;            // 0x10
    unsigned int nF;            // 0x14
    unsigned int nB;            // 0x18
    unsigned int nC;            // 0x1C
    char pad20[0x70 - 0x20];
    unsigned int nSubCount;     // 0x70
    char pad74[0x80 - 0x74];
    Sub_1408D1460 aSubs[3];     // 0x80
};

struct Dirty_1408D1460
{
    bool bDirty;                // 0x00
    unsigned long long nBits[6];// 0x08
};

extern SRWLOCK g_0000000142090630;                  // 0x0000000142090630
extern Dirty_1408D1460* g_0000000141F70400;         // 0x0000000141F70400
extern Record_1408D1460 g_000000014206DA80[0x144];  // 0x000000014206DA80

static __forceinline bool Matches(unsigned int nWanted, unsigned int nValue)
{
    return nWanted != 0xFFFF && nValue == nWanted;
}

// Marks every record that refers to any of the query's ids as dirty.
// 0x00000001408D1460
void sub_00000001408D1460(const Query_1408D1460* pQuery)
{
    AcquireSRWLockExclusive(&g_0000000142090630);
    Dirty_1408D1460* pDirty = g_0000000141F70400;
    for (unsigned long long i = 0; i < 0x144; ++i)
    {
        Record_1408D1460* pRecord = &g_000000014206DA80[i];
        bool bHit = false;
        if (pRecord->bUsed
            && (Matches(pQuery->nA, pRecord->nA) || Matches(pQuery->nB, pRecord->nB) || Matches(pQuery->nE, pRecord->nE)
                || Matches(pQuery->nF, pRecord->nF) || Matches(pQuery->nC, pRecord->nC) || Matches(pQuery->nD, pRecord->nC)))
            bHit = true;
        else
        {
            for (unsigned int j = 0; j < pRecord->nSubCount; ++j)
            {
                Sub_1408D1460* pSub = &pRecord->aSubs[j];
                if (Matches(pQuery->nE, pSub->nE) || Matches(pQuery->nF, pSub->nF) || Matches(pQuery->nG, pSub->nG))
                {
                    bHit = true;
                    break;
                }
            }
        }
        if (bHit)
        {
            pDirty->nBits[i >> 6] |= 1ull << (int)(i & 63);
            pDirty->bDirty = true;
        }
    }
    ReleaseSRWLockExclusive(&g_0000000142090630);
}
