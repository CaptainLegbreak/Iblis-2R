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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_140111C30
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct Path_14090D890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    __forceinline Path_14090D890(const View_140111C30& tText) { sub_0000000140111C30((String_140035890*)this, &tText); }
    ~Path_14090D890()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Resource_14090D890;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_14090D890
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14090D890
{
    unsigned long long aWords[10];

    Function_14090D890() { aWords[0] = 1; }
    ~Function_14090D890()
    {
        Handler_14090D890* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14090D890*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14090D890*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

class RefCount_0000000140847080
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
struct Handle_14090D890
{
    Resource_14090D890* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_14090D890(const Handle_14090D890& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_14090D890()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_14090D890;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_14090D890 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_14090D890& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_14090D890 LoadNow(const Request_14090D890& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14090D890
{
    Path_14090D890 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14090D890 tOnLoaded;           // 0xC0

    Request_14090D890(const View_140111C30& t) : sPath(t), nPriority(100) {}
};

struct Resource_14090D890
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
struct Result_14090D890
{
    void* pData;
    bool Set(Handle_14090D890 tResource);   // 0x000000014097E760
};
struct Job_14090D890
{
    void* pVtbl;                            // 0x00
    View_140111C30 tPath;                   // 0x08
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
    Result_14090D890 tResult;               // 0xD8
    char aPadE0[8];                         // 0xE0
    bool bLoading;                          // 0xE8
};
void Release(Job_14090D890* pJob);   // 0x000000014090D6F0
// iblis: differs the same function, seen through the types this unit names
struct Settings_14090D890;
void sub_000000014090C550(Job_14090D890* pJob, bool bNow, const Settings_14090D890* pUnused, const Settings_14090D890* pSettings);   // 0x000000014090C550
void sub_000000014090CDB0(Job_14090D890* pJob, int nValue);   // 0x000000014090CDB0
// iblis: differs the same function, seen through the types this unit names

struct JobPtr_14090D890
{
    Job_14090D890* p;

    __forceinline JobPtr_14090D890(const JobPtr_14090D890& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    __forceinline ~JobPtr_14090D890()
    {
        if (p)
            Release(p);
    }
};

// Turns the loaded file into the job's result, unless somebody else is at it.
__forceinline void Finish(JobPtr_14090D890 pJob, const Handle_14090D890& tResource)
{
    if (_InterlockedCompareExchange8(&pJob.p->nState, 3, 2) == 2)
    {
        pJob.p->tResult.Set(tResource);
        sub_000000014090CDB0(pJob.p, 0);
        _InterlockedExchange8(&pJob.p->nState, 4);
    }
}

// 0x000000014090D890
bool sub_000000014090D890(JobPtr_14090D890 pJob, void* pUnused, const Settings_14090D890* pSettings)
{
    if (_InterlockedCompareExchange8(&pJob.p->nState, 1, 0) != 0)
    {
        if (pJob.p->bLoading)
        {
            const Handle_14090D890 tResource(GetLoader()->LoadNow(Request_14090D890(pJob.p->tPath)));
            while (pJob.p->GetState() != 4)
                Finish(pJob, tResource);
        }
        else
            return false;
    }
    else
    {
        sub_000000014090C550(pJob.p, true, pSettings, pSettings);
    }
    return true;
}
