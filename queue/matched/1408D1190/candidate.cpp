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

struct sub_0000000140BC7BB0_Object;
struct Shared_140144890
{
    char aUnk0000[0x4688];
    volatile long nRefCount; // 0x4688
};
void sub_00000001408E62C0(Shared_140144890* pObject);  // 0x00000001408E62C0
void sub_0000000140BC8180(void* pList, char* pObject); // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0; // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;                // 0x0000000141E4EC48

struct Ref_1408D1CF0
{
    Shared_140144890* pObject;
};
void sub_00000001408D1CF0(Ref_1408D1CF0* pRef, Shared_140144890* pNew); // 0x00000001408D1CF0

// Drops a reference; the last one cleans the object up and returns it to the free list.
__forceinline void Release_1408D1290(Shared_140144890* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_00000001408E62C0(pObject);
        AcquireSRWLockExclusive(&g_0000000141E4EC48);
        sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141E4EC48);
    }
}

struct Object_1415BB6F0;
extern Object_1415BB6F0* g_0000000141E4EC70;   // 0x0000000141E4EC70

// A counted reference to the shared object.
struct Holder_1408D1190
{
    Shared_140144890* pObject;
    explicit Holder_1408D1190(Shared_140144890* p)
        : pObject(p)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
    ~Holder_1408D1190()
    {
        Release_1408D1290(pObject);
    }
};

struct Pair_1408D1190
{
    unsigned long long a;
    unsigned long long b;
};

// A 0x20-byte cell: two cleared words, a reference and a scale.
struct Cell_1408D1190
{
    Pair_1408D1190 tWords; // 0x00
    Ref_1408D1CF0 tRef;    // 0x10
    float fScale;          // 0x18
    char unk1C[4];
};
extern char g_0000000141E4BF50[];   // 0x0000000141E4BF50

struct Size_1408D1190
{
    int nWidth;
    int nHeight;
};
extern Size_1408D1190 g_0000000141EFC170; // 0x0000000141EFC170

// The size arrives packed in one register: LTCG inlined a callee that took it by value (non-original form).
inline void SetSize(int nWidth, int nHeight)
{
    auto v0_r = nWidth; auto& v0_ = v0_r; int h_ = nHeight; int& nH = h_;
    unsigned long long nPacked = (unsigned int)v0_ | (unsigned long long)(unsigned int)nH << 32;
    if (v0_ != g_0000000141EFC170.nWidth || nH != g_0000000141EFC170.nHeight)
        *reinterpret_cast<unsigned long long*>(&g_0000000141EFC170) = nPacked;
}

// Resets every cell to the current shared object and the given scale, then records the size less a 9-unit border.
// 0x00000001408D1190
void sub_00000001408D1190(const Size_1408D1190* pSize, float fScale)
{
    Holder_1408D1190 tCurrent((*(Shared_140144890**)&g_0000000141E4EC70));
    for (Cell_1408D1190* pCell = ((Cell_1408D1190*)g_0000000141E4BF50); pCell != ((Cell_1408D1190*)g_0000000141E4BF50) + 324; ++pCell)
    {
        Pair_1408D1190 tWords = {};
        pCell->tWords = tWords;
        sub_00000001408D1CF0(&pCell->tRef, tCurrent.pObject);
        pCell->fScale = fScale;
    }
    SetSize(pSize->nWidth - 9, pSize->nHeight - 9);
}
