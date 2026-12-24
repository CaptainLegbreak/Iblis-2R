struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

struct sub_0000000140B4D810_Object;
struct Shared_14011F490
{
    char aUnk0000[0x4688];
    volatile long nRefCount; // 0x4688
};
void sub_0000000140874E90(Shared_14011F490* pObject);  // 0x0000000140874E90
void sub_0000000140B4DDE0(void* pList, char* pObject); // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D5F900; // 0x0000000141D5F900
extern _RTL_SRWLOCK g_0000000141D5F998;                // 0x0000000141D5F998

struct Ref_1408607F0
{
    Shared_14011F490* pObject;
};
void sub_00000001408607F0(Ref_1408607F0* pRef, Shared_14011F490* pNew); // 0x00000001408607F0

// Drops a reference; the last one cleans the object up and returns it to the free list.
__forceinline void Release_14085FD90(Shared_14011F490* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_0000000140874E90(pObject);
        AcquireSRWLockExclusive(&g_0000000141D5F998);
        sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141D5F998);
    }
}

struct Object_14152CF50;
extern Object_14152CF50* g_0000000141D5F9C0;   // 0x0000000141D5F9C0

// A counted reference to the shared object.
struct Holder_14085FC90
{
    Shared_14011F490* pObject;
    explicit Holder_14085FC90(Shared_14011F490* p)
        : pObject(p)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    ~Holder_14085FC90()
    {
        Release_14085FD90(pObject);
    }
};

struct Pair_14085FC90
{
    unsigned long long a;
    unsigned long long b;
};

// A 0x20-byte cell: two cleared words, a reference and a scale.
struct Cell_14085FC90
{
    Pair_14085FC90 tWords; // 0x00
    Ref_1408607F0 tRef;    // 0x10
    float fScale;          // 0x18
    char unk1C[4];
};
extern Cell_14085FC90 g_0000000141D5CCB0;   // 0x0000000141D5CCB0

struct Size_14085FC90
{
    int nWidth;
    int nHeight;
};
extern Size_14085FC90 g_0000000141E0CF00; // 0x0000000141E0CF00

// The size arrives packed in one register: LTCG inlined a callee that took it by value (non-original form).
inline void SetSize(int nWidth, int nHeight)
{
    auto v0_r = nWidth; auto& v0_ = v0_r; int h_ = nHeight; int& nH = h_;
    unsigned long long nPacked = (unsigned int)v0_ | (unsigned long long)(unsigned int)nH << 32;
    if (v0_ != g_0000000141E0CF00.nWidth || nH != g_0000000141E0CF00.nHeight)
        *reinterpret_cast<unsigned long long*>(&g_0000000141E0CF00) = nPacked;
}

// Resets every cell to the current shared object and the given scale, then records the size less a 9-unit border.
// 0x000000014085FC90
void sub_000000014085FC90(const Size_14085FC90* pSize, float fScale)
{
    Holder_14085FC90 tCurrent((*(Shared_14011F490**)&g_0000000141D5F9C0));
    for (Cell_14085FC90* pCell = (&g_0000000141D5CCB0); pCell != (&g_0000000141D5CCB0) + 324; ++pCell)
    {
        Pair_14085FC90 tWords = {};
        pCell->tWords = tWords;
        sub_00000001408607F0(&pCell->tRef, tCurrent.pObject);
        pCell->fScale = fScale;
    }
    SetSize(pSize->nWidth - 9, pSize->nHeight - 9);
}
