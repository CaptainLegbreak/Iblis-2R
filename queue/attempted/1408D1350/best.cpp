// 0x00000001408D1350  mark dirty every cell of the 18x18 slot table that holds the given object, then drop the
// reference this call was given
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140BC7BB0_Object;
struct Shared_140144890
{
    char aUnk0000[0x4688];
    volatile long nRefCount;   // 0x4688
};
void sub_00000001408E62C0(Shared_140144890* pObject);   // 0x00000001408E62C0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;                  // 0x0000000141E4EC48

// Drops a reference; the last one cleans the object up and returns it to the free list.
__forceinline void Release_1408D1350(Shared_140144890* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_00000001408E62C0(pObject);
        AcquireSRWLockExclusive(&g_0000000141E4EC48);
        sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141E4EC48);
    }
}

// A counted reference passed by value: the callee drops it.
struct Ref_1408D1350
{
    Shared_140144890* pObject;
    Ref_1408D1350(const Ref_1408D1350& tOther);
    ~Ref_1408D1350() { Release_1408D1350(pObject); }
};

struct Shared_00000001415BB330;
extern Shared_00000001415BB330* g_0000000141E4BF48;   // 0x0000000141E4BF48
void sub_00000001408CFB80();   // 0x00000001408CFB80

// A 0x20-byte slot whose first word is a reference.
struct Slot_1408D1290
{
    Shared_140144890* pObject;              // 0x00
    char unk0x08[0x18];
};
extern Slot_1408D1290 g_0000000141E4BF60[324];   // 0x0000000141E4BF60

extern char g_0000000142090630[]; // 0x0000000142090630

struct Cell_1408D1350
{
    int nX;
    int nY;
};
extern int g_0000000141F703F0; // 0x0000000141F703F0
extern int g_0000000141F703F4; // 0x0000000141F703F4

// The cell's index in the 18x18 table after scrolling by the view origin, wrapping both ways.
// Kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001408CE7E0
static __declspec(noinline) int sub_00000001408CE7E0(Cell_1408D1350 tCell)
{
    int nX = g_0000000141F703F0 + tCell.nX;
    if (nX < 0)
        nX += 18 * (1 - nX / 18);
    nX %= 18;
    int nY = g_0000000141F703F4 + tCell.nY;
    if (nY < 0)
        nY += 18 * (1 - nY / 18);
    nY %= 18;
    return nX + nY * 18;
}

// Cells to redraw: a dirty flag and one bit per cell.
struct Dirty_1408D1350
{
    bool bDirty;                            // 0x00
    char pad01[7];
    unsigned long long aBits[8];            // 0x08

    void Set(unsigned long long nBit)
    {
        aBits[nBit >> 6] |= 1ull << (nBit & 63);
    }
};
extern Dirty_1408D1350* g_0000000141F70400; // 0x0000000141F70400

// 0x00000001408D1350
void sub_00000001408D1350(Ref_1408D1350 tRef)
{
    if (g_0000000141E4BF48)
        sub_00000001408CFB80();
    AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(g_0000000142090630));
    Dirty_1408D1350* pDirty = g_0000000141F70400;
    for (int i = 0; i < 324; ++i)
    {
        if (g_0000000141E4BF60[i].pObject == tRef.pObject)
        {
            pDirty->Set(sub_00000001408CE7E0(Cell_1408D1350{ i % 18, i / 18 }));
            pDirty->bDirty = true;
        }
    }
    ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(g_0000000142090630));
}
