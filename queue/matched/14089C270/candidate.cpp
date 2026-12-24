// iblis: std:c++17
// make sure a job has been run: do it here if nobody has begun, otherwise help with a job whose file is being loaded
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct View_1400F2880
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct Path_14089C270
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    __forceinline Path_14089C270(const View_1400F2880& tText) { sub_00000001400F2880((String_1400357E0*)this, &tText); }
    ~Path_14089C270()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Resource_14089C270;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_14089C270
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14089C270
{
    unsigned long long aWords[10];

    Function_14089C270() { aWords[0] = 1; }
    ~Function_14089C270()
    {
        Handler_14089C270* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14089C270*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14089C270*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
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

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_14089C270
{
    Resource_14089C270* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_14089C270(const Handle_14089C270& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_14089C270()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_14089C270;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_14089C270 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_14089C270& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_14089C270 LoadNow(const Request_14089C270& tRequest, int nMode = 0)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14089C270
{
    Path_14089C270 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14089C270 tOnLoaded;           // 0xC0

    Request_14089C270(const View_1400F2880& t) : sPath(t), nPriority(100) {}
};

struct Resource_14089C270
{
    int nState;                             // 0x00
    void* pData;                            // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline int GetState() const
    {
        const int n = nState;
        _ReadWriteBarrier();                // an atomic load
        return n;
    }
};

extern "C" char _InterlockedCompareExchange8(char volatile* pTarget, char nValue, char nComparand);
#pragma intrinsic(_InterlockedCompareExchange8)

// What a finished job made of its file.
struct Result_14089C270
{
    void* pData;
    bool Set(Handle_14089C270 tResource);   // 0x000000014090BBC0
};
struct Job_14089C270
{
    void* pVtbl;                            // 0x00
    View_1400F2880 tPath;                   // 0x08
    char aPad18[0xAC];                      // 0x18
    long volatile nRefs;                    // 0xC4
    char nState;                   // 0xC8
    __forceinline char GetState() const
    {
        const char n = nState;
        _ReadWriteBarrier();
        return n;
    }
    char aPadC9[0xF];                       // 0xC9
    Result_14089C270 tResult;               // 0xD8
    char aPadE0[8];                         // 0xE0
    bool bLoading;                          // 0xE8
};
void Release(Job_14089C270* pJob);   // 0x000000014089C0D0
// iblis: differs the same function, seen through the types this unit names
struct Settings_14089C270;
void sub_000000014089AF30(Job_14089C270* pJob, bool bNow, const Settings_14089C270* pUnused, const Settings_14089C270* pSettings);   // 0x000000014089AF30
void sub_000000014089B790(Job_14089C270* pJob, int nValue);   // 0x000000014089B790
// iblis: differs the same function, seen through the types this unit names

struct JobPtr_14089C270
{
    Job_14089C270* p;

    __forceinline JobPtr_14089C270(const JobPtr_14089C270& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    __forceinline ~JobPtr_14089C270()
    {
        if (p)
            Release(p);
    }
};

// Turns the loaded file into the job's result, unless somebody else is at it.
__forceinline void Finish(JobPtr_14089C270 pJob, const Handle_14089C270& tResource)
{
    if (_InterlockedCompareExchange8(&pJob.p->nState, 3, 2) == 2)
    {
        pJob.p->tResult.Set(tResource);
        sub_000000014089B790(pJob.p, 0);
        _InterlockedExchange8(&pJob.p->nState, 4);
    }
}

// 0x000000014089C270
bool sub_000000014089C270(JobPtr_14089C270 pJob, void* pUnused, const Settings_14089C270* pSettings)
{
    if (_InterlockedCompareExchange8(&pJob.p->nState, 1, 0) != 0)
    {
        if (pJob.p->bLoading)
        {
            const Handle_14089C270 tResource(GetLoader()->LoadNow(Request_14089C270(pJob.p->tPath)));
            while (pJob.p->GetState() != 4)
                Finish(pJob, tResource);
        }
        else
            return false;
    }
    else
    {
        sub_000000014089AF30(pJob.p, true, pSettings, pSettings);
    }
    return true;
}
