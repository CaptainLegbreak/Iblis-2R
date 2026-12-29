#include <new>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141E07690;   // 0x0000000141E07690
struct Lock_1405DC6D0
{
    _RTL_SRWLOCK tLock;
    void Acquire() { AcquireSRWLockExclusive(&tLock); }
    Lock_1405DC6D0() { InitializeSRWLock(&tLock); }
};
struct Two_1405DC6D0 { void* a; void* b; Two_1405DC6D0() : a(nullptr), b(nullptr) {} };
struct Levels_1405DC6D0 { int n; float a, b, c; Levels_1405DC6D0() : n(0), a(1.0f), b(0.5f), c(1.0f) {} };
struct Levels2_1405DC6D0 { int n = 0; float a = 1.0f; float b = 0.5f; float c = 1.0f; Levels2_1405DC6D0() {} };
struct Place_1405DC6D0 { union { void* p; float f[2]; }; int n; Place_1405DC6D0() : p(nullptr), n(0) {} };
struct Loop_1405DC6D0 { int a, b, c; Loop_1405DC6D0() : a(0), b(1), c(0) {} };
struct Fade_1405DC6D0 { float a, b; Fade_1405DC6D0() : a(1.0f), b(0.0f) {} };
struct Place2_1405DC6D0 { void* p; int n; };
struct Place3_1405DC6D0 { void* p; int n; Place3_1405DC6D0() { Clear(); } void Clear() { p = nullptr; n = 0; } };
struct Place4_1405DC6D0 { long long p; int n; Place4_1405DC6D0() { n = 0; p = n; } };
struct V2_1405DC6D0 { float x, y; V2_1405DC6D0(float a, float b) : x(a), y(b) {} };
struct Pair2_1405DC6D0 { void* a; void* b; };
struct Place5_1405DC6D0 { float p[2] = {}; int n = 0; };
struct Sound_1405DC6D0
{
    void SetKind(int n) { nKind = n; }
    Lock_1405DC6D0 tFirst;                         // 0x00
    Lock_1405DC6D0 tSecond;                        // 0x08
    Two_1405DC6D0 t10;
    int n20 = 0; float f24 = 1.0f; float f28 = 0.5f; float f2C = 1.0f;
    float p30[3] = {}; bool b3C = false;
    int n40 = 0; int n44 = 1; int n48 = 0; int n4C = 0;
    float f50 = 1.0f; float f54 = 0.0f; int n58;
    bool b5C = false; int nKind = 0; bool b64 = false; bool b65 = false; int n68 = 0;
};
extern void* g_000000014164FF68[];   // 0x000000014164FF68
struct RefCount_1405DC6D0
{
    void* pVtbl;                            // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    union { Sound_1405DC6D0 tSound; };             // 0x10

    RefCount_1405DC6D0() : nUses(1), nWeaks(1) { pVtbl = g_000000014164FF68; ::new (static_cast<void*>(&tSound)) Sound_1405DC6D0(); }
};
struct Entry_1405DEEA0
{
    Sound_1405DC6D0* pObject;                      // 0x00
    RefCount_1405DC6D0* pRefCount;                 // 0x08
};
struct Vector_141527AB0;
void PushBack_1405DEEA0(Vector_141527AB0* pVector, const Entry_1405DEEA0& tValue);   // 0x00000001405DEEA0
inline Entry_1405DEEA0 Make()
{
    void* pMemory = GetAllocator()->Allocate(0x80, 0x10);
    RefCount_1405DC6D0* p = pMemory ? ::new (pMemory) RefCount_1405DC6D0() : nullptr;
    Entry_1405DEEA0 t; t.pObject = &p->tSound; t.pRefCount = p; return t;
}

struct Guard_1405DC6D0
{
    _RTL_SRWLOCK* pLock;
    explicit Guard_1405DC6D0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard_1405DC6D0() { ReleaseSRWLockExclusive(pLock); }
};
struct Shared_1405DC6D0 : Entry_1405DEEA0
{
    Shared_1405DC6D0(const Entry_1405DEEA0& t) { pRefCount = t.pRefCount; pObject = t.pObject; }
    Shared_1405DC6D0(Shared_1405DC6D0&& t) { pObject = t.pObject; pRefCount = t.pRefCount; }
};
inline RefCount_1405DC6D0* MakeSound() { void* pMemory = GetAllocator()->Allocate(0x80, 0x10); return pMemory ? ::new (pMemory) RefCount_1405DC6D0() : nullptr; }

inline void* AllocateSound() { return GetAllocator()->Allocate(0x80, 0x10); }
struct SharedB_1405DC6D0 : Entry_1405DEEA0 { SharedB_1405DC6D0() { pObject = nullptr; pRefCount = nullptr; } void Set(Sound_1405DC6D0* a, RefCount_1405DC6D0* b) { pObject = a; pRefCount = b; } };
inline SharedB_1405DC6D0 MakeB() { void* pMemory = AllocateSound(); RefCount_1405DC6D0* p = pMemory ? ::new (pMemory) RefCount_1405DC6D0() : nullptr; SharedB_1405DC6D0 t; t.Set(&p->tSound, p); return t; }

inline void LockIt(_RTL_SRWLOCK& t) { AcquireSRWLockExclusive(&t); }

// Makes a sound of a kind and adds it to the list of all.
// 0x00000001405DC6D0
Entry_1405DEEA0* sub_00000001405DC6D0(Entry_1405DEEA0* pResult, int nKind)
{
    SharedB_1405DC6D0 t = MakeB();
    Sound_1405DC6D0* const pSound = t.pObject; pSound->nKind = nKind;
    LockIt(g_0000000141E07690);
    PushBack_1405DEEA0(nullptr, t);
    pResult->pObject = t.pObject;
    pResult->pRefCount = t.pRefCount;
    ReleaseSRWLockExclusive(&g_0000000141E07690);
    return pResult;
}
