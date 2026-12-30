#include <new>
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
typedef char* va_list_140279340;
extern "C" void __cdecl __va_start(va_list_140279340*, ...);
#pragma intrinsic(__va_start)

// The verified log stub, kept in the unit so that the compiler knows which registers it leaves alone.
// 0x0000000140279340
static __declspec(noinline) void sub_0000000140279340(void* pA, const char* szFormat, ...)
{
    va_list_140279340 args;
    __va_start(&args, szFormat);
    args = nullptr;                         // non-original: stands in for va_end
}
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* p);
#pragma intrinsic(_InterlockedDecrement, _InterlockedExchangeAdd, _InterlockedCompareExchange)
__forceinline long Down(long volatile* p)
{
    long n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}

// The counts of a shared object.
struct RefCount
{
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline RefCount() : nUses(1), nWeaks(1) {}
    virtual void* Deleting(unsigned int nFlags);
    virtual void* GetDeleter();
    virtual void Destroy();
    virtual void DeleteThis();

    __forceinline bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (Down(&nWeaks) == 0)
                DeleteThis();
        }
    }
};
// A group of zones that can be desecrated between two times.
struct Zone
{
    long long nStart;                       // 0x000
    long long nEnd;                         // 0x008
    char unk0x010[0x288];

    __forceinline bool Holds(long long n) const { return n >= nStart && n < nEnd; }
};
struct Zones
{
    Zone* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Zone* Begin() const { return pData; }
    __forceinline Zone* End() const { return pData + nSize; }
};
// A shared reference; a copy of one whose object is gone is empty.
struct ZonesRef
{
    Zones* pObject;                         // 0x00
    RefCount* pRefCount;                    // 0x08

    __forceinline ZonesRef() : pObject(nullptr), pRefCount(nullptr) {}
    __forceinline ZonesRef(const ZonesRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~ZonesRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    __forceinline void Swap(ZonesRef& t)
    {
        Zones* pOther = t.pObject;
        t.pObject = pObject;
        pObject = pOther;
        RefCount* const pOtherCount = t.pRefCount;
        t.pRefCount = pRefCount;
        pRefCount = pOtherCount;
    }
    __forceinline ZonesRef& operator=(const ZonesRef& t)
    {
        ZonesRef(t).Swap(*this);
        return *this;
    }
};
extern ZonesRef g_0000000141D261B8;   // 0x0000000141D261B8
// iblis: differs 0x000000014027A0E0 names the reference's two halves as globals of their own; this function copies it whole
extern ZonesRef g_0000000141E9E448;   // 0x0000000141E9E448
// The current group of zones. It is defined here, as the link saw it: nothing outside this function has its address.
static Zone* g_0000000141E7D7B0;   // 0x0000000141E7D7B0
void sub_0000000140279BB0();   // 0x0000000140279BB0
void sub_00000001415249E0();   // 0x00000001415249E0

struct Object_140279540;
Object_140279540* sub_0000000140279540();   // 0x0000000140279540
struct Timer_1402795C0;
struct Source_1402795C0;
void sub_00000001402795C0(Timer_1402795C0* pThis, const Source_1402795C0* pSource);   // 0x00000001402795C0

// The zones that the current one was chosen from.
struct Initializer_140279E90
{
    Initializer_140279E90()
    {
        new (&g_0000000141E9E448) ZonesRef();
        atexit(sub_00000001415249E0);
    }
};
static __forceinline ZonesRef& GetChosenFrom()
{
    static Initializer_140279E90 s_tInit;
    return g_0000000141E9E448;
}

template <class F>
static __forceinline Zone* FindIf(Zone* p, Zone* pEnd, F f)
{
    for (; p != pEnd; ++p)
    {
        if (f(*p))
            break;
    }
    return p;
}

// The group of zones that is desecrated at a time, or null; tells whether the list has changed since the last call.
// 0x0000000140279E90
Zone* sub_0000000140279E90(long long nNow, bool* pbChanged)
{
    if (!g_0000000141D261B8.pObject)
        sub_0000000140279BB0();
    const ZonesRef tZones = g_0000000141D261B8;
    Zone* pResult = nullptr;
    if (pbChanged)
        *pbChanged = false;
    ZonesRef& rChosenFrom = GetChosenFrom();
    if (rChosenFrom.pObject != tZones.pObject)
    {
        rChosenFrom = tZones;
        g_0000000141E7D7B0 = nullptr;
        if (pbChanged)
            *pbChanged = true;
    }
    if (tZones.pObject && (!g_0000000141E7D7B0 || !g_0000000141E7D7B0->Holds(nNow)))
    {
        Zone* const p = FindIf(tZones.pObject->Begin(), tZones.pObject->End(), [nNow](const Zone& t) { return t.Holds(nNow); });
        if (p == tZones.pObject->End())
        {
            g_0000000141E7D7B0 = nullptr;
            return pResult;
        }
        sub_0000000140279340((void*)"Desecrate", "Selected config start time: %ld end time: %ld (now: %ld)", p->nStart, p->nEnd, nNow);
        g_0000000141E7D7B0 = p;
        Timer_1402795C0* const pTimer = reinterpret_cast<Timer_1402795C0*>(sub_0000000140279540());
        sub_00000001402795C0(pTimer, reinterpret_cast<const Source_1402795C0*>(g_0000000141E7D7B0));
    }
    pResult = g_0000000141E7D7B0;
    return pResult;
}
