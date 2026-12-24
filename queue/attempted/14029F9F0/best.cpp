// iblis: std:c++17
// load a file and build an object from it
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
struct Path_14086FF90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    __forceinline Path_14086FF90(const View_1400F2880& tText) { sub_00000001400F2880((String_1400357E0*)this, &tText); }
    ~Path_14086FF90()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_14086FF90
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14086FF90
{
    unsigned long long aWords[10];

    Function_14086FF90() { aWords[0] = 1; }
    ~Function_14086FF90()
    {
        Handler_14086FF90* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14086FF90*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14086FF90*>(this);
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
struct Handle_14086FF90
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_14086FF90(const Handle_14086FF90& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_14086FF90()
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

struct Request_14086FF90;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_14086FF90 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_14086FF90& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_14086FF90 LoadNow(const Request_14086FF90& tRequest, int nMode = 0)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }


// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14086FF90
{
    Path_14086FF90 sPath;                   // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14086FF90 tOnLoaded;           // 0xC0

    Request_14086FF90(const View_1400F2880& t) : sPath(t), nPriority(100) {}
};

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    void reserve(unsigned long long nLength);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Path_14029F9F0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    Path_14029F9F0(const View_1400F2880* pView)
    {
        String_1400357E0* pString = (String_1400357E0*)this;
        pString->nSize = 0;
        pString->pData = pString->aBuffer;
        pString->nCapacity = 0x800000000000000F;
        pString->pData[0] = 0;
        const char* pText = pView->pText;
        struct W_nLength_8 { unsigned long long v; }; W_nLength_8 w_nLength; w_nLength.v = pView->nLength; unsigned long long& nLength = w_nLength.v;
        pString->nCapacity = 0x800000000000009A;
        pString->reserve(nLength);
        if (nLength != 0)
        {
            memcpy(pString->pData, pText, nLength);
        }
        pString->pData[nLength] = 0;
        pString->nSize = nLength;
    }
    ~Path_14029F9F0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    operator const View_1400F2880&() const { return *reinterpret_cast<const View_1400F2880*>(this); }
};

struct Ds1Cache_14029F9F0
{
    int nLoaded;                    // 0x00
    char unk0x04[0x14];
};
extern Ds1Cache_14029F9F0 g_0000000141D26320[6];    // 0x0000000141D26320
extern View_1400F2880 g_0000000141901130[6];        // 0x0000000141901130
extern void* g_0000000141642940[];            // 0x0000000141642940

// Starts loading the act's combined DS1 file unless it is loaded already; the callback keeps the act.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x000000014029F9F0
void sub_000000014029F9F0(unsigned char nAct)
{
    ParamHold<unsigned char> t_nAct(nAct);
    if (t_nAct.v > 5 || g_0000000141D26320[t_nAct.v].nLoaded)
    {
        return;
    }

    Path_14029F9F0 sPath(&g_0000000141901130[t_nAct.v]);
    ((String_1400357E0*)&sPath)->append("combined_ds1.bin", 16);

    Request_14086FF90 tRequest(sPath);
    tRequest.tOnLoaded.aWords[0] = (unsigned long long)g_0000000141642940;
    *(unsigned char*)&tRequest.tOnLoaded.aWords[1] = t_nAct.v;
    GetLoader()->LoadNow(tRequest);
}
