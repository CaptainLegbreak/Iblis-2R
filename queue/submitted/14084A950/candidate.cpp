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

struct RefCount_14090FB40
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

struct Object_14084A950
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

// A weak handle: assigning from one takes a strong reference, which 0x00000001401ADFB0 does out of line.
struct Handle_14090FB40
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001401ADFB0
};

struct Strong_14084A950
{
    Object_14084A950* pObject;              // 0x00
    RefCount_14090FB40* pControl;           // 0x08

    __forceinline Strong_14084A950(const Handle_14090FB40& tOther)
    {
        pControl = (RefCount_14090FB40*)tOther.pControl;
        pObject = (Object_14084A950*)tOther.pObject;
        if (pControl && !pControl->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Strong_14084A950()
    {
        if (pControl)
            pControl->Decref();
    }
};

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Result_14084A950 : Handle_14090FB40
{
    __forceinline Result_14084A950() { pObject = nullptr; pControl = nullptr; }
    Result_14084A950(const Result_14084A950& tOther);
    ~Result_14084A950();
};

struct Lock_14084A950
{
    _RTL_CRITICAL_SECTION* pSection;

    __forceinline Lock_14084A950(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_14084A950() { LeaveCriticalSection(pSection); }
};

struct Registry_14084A950
{
    char tLock[0x28];                       // 0x00
    Handle_14090FB40* pHandles;             // 0x28
    unsigned long long nHandles;            // 0x30

    Handle_14090FB40* begin() { return pHandles; }
    Handle_14090FB40* end() { return pHandles + nHandles; }

    Result_14084A950 sub_000000014084A950(const unsigned long long& nKey, int nKind);
};

// Returns the first registered object, still free of an owner and a request, that has this key and kind; the handle
// is empty when there is none.
// 0x000000014084A950
Result_14084A950 Registry_14084A950::sub_000000014084A950(const unsigned long long& nKey, int nKind)
{
    Lock_14084A950 tGuard((_RTL_CRITICAL_SECTION*)this);
    Result_14084A950 tResult;
    for (Handle_14090FB40* it = begin(); it != end(); ++it)
    {
        Strong_14084A950 tStrong(*it);
        Object_14084A950* p = tStrong.pObject;
        if (p->pB0 == nullptr && p->p68 == nullptr && p->nKey == nKey && p->nKind == nKind)
        {
            tResult.Handle_14090FB40::operator=(*it);
            break;
        }
    }
    
    return tResult;
}
