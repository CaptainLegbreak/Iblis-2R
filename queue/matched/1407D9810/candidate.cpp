extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct RefCount_14089E520
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    Atomic<long> nUses;    // 0x08
    Atomic<long> nWeaks;   // 0x0C

    __forceinline void Decwref()
    {
        long n = _InterlockedExchangeAdd(&nWeaks, -1);
        if (n - 1 == 0)
            DeleteThis();
    }
    __forceinline void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
    bool IncrefNz()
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
};

struct Object_1407D9810
{
    char unk0x00[0x20];
    unsigned long long nKey;                // 0x20
    char unk0x28[0x30 - 0x28];
    int nKind;                              // 0x30
    char unk0x34[0x68 - 0x34];
    void* p68;                              // 0x68
    char unk0x70[0xB0 - 0x70];
    void* pB0;                              // 0xB0
};

// A weak handle: assigning from one takes a strong reference, which 0x0000000140170660 does out of line.
struct Handle_14089E520
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x0000000140170660
};

struct Strong_1407D9810
{
    Object_1407D9810* pObject;              // 0x00
    RefCount_14089E520* pControl;           // 0x08

    __forceinline Strong_1407D9810(const Handle_14089E520& tOther)
    {
        pControl = (RefCount_14089E520*)tOther.pControl;
        pObject = (Object_1407D9810*)tOther.pObject;
        if (pControl && !pControl->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Strong_1407D9810()
    {
        if (pControl)
            pControl->Decref();
    }
};

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Result_1407D9810 : Handle_14089E520
{
    __forceinline Result_1407D9810() { pObject = nullptr; pControl = nullptr; }
    Result_1407D9810(const Result_1407D9810& tOther);
    ~Result_1407D9810();
};

struct Lock_1407D9810
{
    _RTL_CRITICAL_SECTION* pSection;

    __forceinline Lock_1407D9810(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_1407D9810() { LeaveCriticalSection(pSection); }
};

struct Registry_1407D9810
{
    char tLock[0x28];                       // 0x00
    Handle_14089E520* pHandles;             // 0x28
    unsigned long long nHandles;            // 0x30

    Handle_14089E520* begin() { return pHandles; }
    Handle_14089E520* end() { return pHandles + nHandles; }

    Result_1407D9810 sub_00000001407D9810(const unsigned long long& nKey, int nKind);
};

// Returns the first registered object, still free of an owner and a request, that has this key and kind; the handle
// is empty when there is none.
// 0x00000001407D9810
Result_1407D9810 Registry_1407D9810::sub_00000001407D9810(const unsigned long long& nKey, int nKind)
{
    Lock_1407D9810 tGuard((_RTL_CRITICAL_SECTION*)this);
    Result_1407D9810 tResult;
    for (Handle_14089E520* it = begin(); it != end(); ++it)
    {
        Strong_1407D9810 tStrong(*it);
        Object_1407D9810* p = tStrong.pObject;
        if (p->pB0 == nullptr && p->p68 == nullptr && p->nKey == nKey && p->nKind == nKind)
        {
            tResult.Handle_14089E520::operator=(*it);
            break;
        }
    }
    
    return tResult;
}
