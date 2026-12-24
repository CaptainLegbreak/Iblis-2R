inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

extern void* g_000000014164E4C0[];   // 0x000000014164E4C0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140587810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18
};

void sub_00000001400F2880(String_140587810* pString, const void* pView);   // 0x00000001400F2880
String_140587810* sub_00000001400648B0(String_140587810* pString, const char* pText, unsigned long long nCount);   // 0x00000001400648B0

struct RefCount_140587810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

struct Resource_140587810
{
    char aPad[0x128];                       // 0x000
    volatile char b128;                     // 0x128
    char bRequested;                        // 0x129
};

template <class T> struct SharedRef
{
    T* pObject;                             // 0x00
    RefCount_140587810* pRefCount;          // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(const SharedRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    __forceinline ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_140587810
{
    virtual void Destroy(int nFlags);
};
struct Holder_140587810;
struct Function_140587810
{
    unsigned long long aWords[9];

    __forceinline Function_140587810& operator=(const Holder_140587810& h);

    __forceinline void Clear()
    {
        Handler_140587810* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Handler_140587810*>(aWords[0] & ~1ULL)
            : reinterpret_cast<Handler_140587810*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
Function_140587810* sub_000000014050DEF0(Function_140587810* pThis, const Function_140587810* pOther);   // 0x000000014050DEF0
void sub_0000000140061370(void* pThis);   // 0x0000000140061370

struct LoadRequest
{
    String_140587810 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140587810 tOnLoaded;           // 0xC0

    __forceinline LoadRequest(const LoadRequest& t)
    {
        sub_00000001400F2880(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014050DEF0(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~LoadRequest() { sub_0000000140061370(this); }
};

struct Holder_140587810
{
    void** pTable;                          // 0x00
    int nMode;                              // 0x08
    char aPad0C[4];                         // 0x0C
    Resource_140587810* pObject;            // 0x10
    RefCount_140587810* pRefCount;          // 0x18

    __forceinline Holder_140587810(int n, const SharedRef<Resource_140587810>& t) : pTable(g_000000014164E4C0), nMode(n)
    {
        pObject = t.pObject;
        pRefCount = t.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
__forceinline Function_140587810& Function_140587810::operator=(const Holder_140587810& h)
{
    Clear();
    Holder_140587810* p = reinterpret_cast<Holder_140587810*>(this);
    p->pTable = h.pTable;
    p->nMode = h.nMode;
    p->pObject = h.pObject;
    p->pRefCount = h.pRefCount;
    return *this;
}

struct LoadResult
{
    SharedRef<Resource_140587810> tResource;   // 0x00
    bool bLoaded;                             // 0x10
};

LoadResult sub_0000000141405F7240(LoadRequest tRequest);   // 0x0000000141405F7240
void* sub_00000001405883E0();
struct Loader_140587810
{
    SharedRef<Resource_140587810> LoadResource(const LoadRequest& tRequest, int nMode);   // 0x000000014074A0B0
};
Loader_140587810* sub_0000000140749CE0();   // 0x0000000140749CE0

// 0x0000000140587810
SharedRef<Resource_140587810> sub_0000000140587810(LoadRequest tRequest, int nMode)
{
    if (tRequest.sPath.nSize == 0)
        sub_00000001400648B0(&tRequest.sPath, "[default_scene]", 15);
    LoadResult tLoaded = sub_0000000141405F7240(tRequest);
    SharedRef<Resource_140587810> tResource = tLoaded.tResource;
    if (!tResource.pObject)
        return SharedRef<Resource_140587810>();
    if (!tResource.pObject->b128)
    {
        if (tLoaded.bLoaded)
        {
            if (nMode == 0)
            {
                while (!tResource.pObject->b128)
                    Sleep(0);
            }
        }
        else
        {
            tRequest.tOnLoaded = Holder_140587810(nMode, tResource);
            sub_0000000140749CE0()->LoadResource(tRequest, nMode);
        }
    }
    return tResource;
}
