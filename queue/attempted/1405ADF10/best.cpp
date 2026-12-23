inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

extern void* g_00000001417398E8[];   // 0x00000001417398E8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1405ADF10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18
};

void sub_0000000140111C30(String_1405ADF10* pString, const void* pView);   // 0x0000000140111C30
String_1405ADF10* sub_0000000140069E00(String_1405ADF10* pString, const char* pText, unsigned long long nCount);   // 0x0000000140069E00

struct RefCount_1405ADF10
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

struct Resource_1405ADF10
{
    char aPad[0x128];                       // 0x000
    volatile char b128;                     // 0x128
    char bRequested;                        // 0x129
};

template <class T> struct SharedRef
{
    T* pObject;                             // 0x00
    RefCount_1405ADF10* pRefCount;          // 0x08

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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_1405ADF10
{
    virtual void Destroy(int nFlags);
};
struct Holder_1405ADF10;
struct Function_1405ADF10
{
    unsigned long long aWords[9];

    __forceinline Function_1405ADF10& operator=(const Holder_1405ADF10& h);

    __forceinline void Clear()
    {
        Handler_1405ADF10* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Handler_1405ADF10*>(aWords[0] & ~1ULL)
            : reinterpret_cast<Handler_1405ADF10*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
Function_1405ADF10* sub_000000014057C900(Function_1405ADF10* pThis, const Function_1405ADF10* pOther);   // 0x000000014057C900
void sub_0000000140066270(void* pThis);   // 0x0000000140066270

struct LoadRequest
{
    String_1405ADF10 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1405ADF10 tOnLoaded;           // 0xC0

    __forceinline LoadRequest(const LoadRequest& t)
    {
        sub_0000000140111C30(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014057C900(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~LoadRequest() { sub_0000000140066270(this); }
};

struct Holder_1405ADF10
{
    void** pTable;                          // 0x00
    int nMode;                              // 0x08
    char aPad0C[4];                         // 0x0C
    Resource_1405ADF10* pObject;            // 0x10
    RefCount_1405ADF10* pRefCount;          // 0x18

    __forceinline Holder_1405ADF10(int n, const SharedRef<Resource_1405ADF10>& t) : pTable(g_00000001417398E8), nMode(n)
    {
        pObject = t.pObject;
        pRefCount = t.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
__forceinline Function_1405ADF10& Function_1405ADF10::operator=(const Holder_1405ADF10& h)
{
    Clear();
    Holder_1405ADF10* p = reinterpret_cast<Holder_1405ADF10*>(this);
    p->pTable = h.pTable;
    p->nMode = h.nMode;
    p->pObject = h.pObject;
    p->pRefCount = h.pRefCount;
    return *this;
}

struct LoadResult
{
    SharedRef<Resource_1405ADF10> tResource;   // 0x00
    bool bLoaded;                             // 0x10
};

LoadResult sub_00000001405ADB20(LoadRequest tRequest);   // 0x00000001405ADB20
void* sub_00000001405F7240();
struct Loader_1405ADF10
{
    SharedRef<Resource_1405ADF10> LoadResource(const LoadRequest& tRequest, int nMode);   // 0x00000001407B9D60
};
Loader_1405ADF10* sub_00000001407B9990();   // 0x00000001407B9990

// 0x00000001405ADF10
SharedRef<Resource_1405ADF10> sub_00000001405ADF10(LoadRequest tRequest, int nMode)
{
    if (tRequest.sPath.nSize == 0)
        sub_0000000140069E00(&tRequest.sPath, "[default_overlay]", 17);
    LoadResult tLoaded = sub_00000001405ADB20(tRequest);
    SharedRef<Resource_1405ADF10> tResource = tLoaded.tResource;
    if (!tResource.pObject)
        return SharedRef<Resource_1405ADF10>();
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
            tRequest.tOnLoaded = Holder_1405ADF10(nMode, tResource);
            sub_00000001407B9990()->LoadResource(tRequest, nMode);
        }
    }
    return tResource;
}
