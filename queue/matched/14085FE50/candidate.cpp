// 0x000000014085FE50  mark dirty every cell of the 18x18 slot table that holds the given object, then drop the
// reference this call was given
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140B4D810_Object;
struct Shared_14011F490
{
    char aUnk0000[0x4688];
    long nRefCount;            // 0x4688
};
void sub_0000000140874E90(Shared_14011F490* pObject);   // 0x0000000140874E90
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900
extern _RTL_SRWLOCK g_0000000141D5F998;                  // 0x0000000141D5F998

// Drops a reference; the last one cleans the object up and returns it to the free list.
__forceinline void Release_14085FE50(Shared_14011F490* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_0000000140874E90(pObject);
        AcquireSRWLockExclusive(&g_0000000141D5F998);
        sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141D5F998);
    }
}

// A counted reference passed by value: the callee drops it.
struct Ref_14085FE50
{
    Shared_14011F490* pObject;
    Ref_14085FE50(const Ref_14085FE50& tOther);
    ~Ref_14085FE50() { Release_14085FE50(pObject); }
};

struct Shared_000000014152CB90;
extern Shared_000000014152CB90* g_0000000141D5CCA0;   // 0x0000000141D5CCA0
void sub_000000014085E680();   // 0x000000014085E680

// A 0x20-byte slot whose first word is a reference.
struct Slot_14085FD90
{
    Shared_14011F490* pObject;              // 0x00
    char unk0x08[0x18];
};
extern Slot_14085FD90 g_0000000141D5CCC0[324];   // 0x0000000141D5CCC0

extern char g_0000000141FA1020[]; // 0x0000000141FA1020

struct Cell_14085FE50
{
    int nX;
    int nY;
};
extern int g_0000000141E81160; // 0x0000000141E81160
extern int g_0000000141E81164; // 0x0000000141E81164

// Brings a value into the range from nMin to nMax by whole turns.
static __forceinline int Wrap(int n, int nMin, int nMax)
{
    const int nCount = nMax - nMin + 1;
    if (n < nMin)
        n += nCount * ((nMin - n) / nCount + 1);
    return nMin + (n - nMin) % nCount;
}

// The cell's index in the 18x18 table after scrolling by the view origin, wrapping both ways.
// Kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x000000014085D2E0
static __declspec(noinline) int sub_000000014085D2E0(Cell_14085FE50 tCell)
{
    const int nX = Wrap(tCell.nX + g_0000000141E81160, 0, 17);
    const int nY = Wrap(tCell.nY + g_0000000141E81164, 0, 17);
    return nX + nY * 18;
}

// Cells to redraw: a dirty flag and one bit per cell.
struct Dirty_14085FE50
{
    bool bDirty;                            // 0x00
    char pad01[7];
    unsigned long long aBits[8];            // 0x08

    void Set(unsigned long long nBit, bool bOn)
    {
        const unsigned long long nWord = nBit >> 6;
        const unsigned long long nMask = 1ull << (nBit & 63);
        if (bOn)
            aBits[nWord] |= nMask;
        else
            aBits[nWord] &= ~nMask;
    }
};
extern Dirty_14085FE50* g_0000000141E81158; // 0x0000000141E81158

// 0x000000014085FE50
void sub_000000014085FE50(Ref_14085FE50 tRef)
{
    if (g_0000000141D5CCA0)
        sub_000000014085E680();
    AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(g_0000000141FA1020));
    Dirty_14085FE50* pDirty = g_0000000141E81158;
    for (int i = 0; i < 324; ++i)
    {
        if (g_0000000141D5CCC0[i].pObject == tRef.pObject)
        {
            const int nRow = i / 18;
            pDirty->Set(sub_000000014085D2E0(Cell_14085FE50{ i - nRow * 18, nRow }), true);
            pDirty->bDirty = true;
        }
    }
    ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(g_0000000141FA1020));
}
