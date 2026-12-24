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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_140111C30
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct Path_1408E13C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    __forceinline Path_1408E13C0(const View_140111C30& tText) { sub_0000000140111C30((String_140035890*)this, &tText); }
    ~Path_1408E13C0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_1408E13C0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1408E13C0
{
    unsigned long long aWords[10];

    Function_1408E13C0() { aWords[0] = 1; }
    ~Function_1408E13C0()
    {
        Handler_1408E13C0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1408E13C0*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1408E13C0*>(this);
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
struct Handle_1408E13C0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_1408E13C0(const Handle_1408E13C0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1408E13C0()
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

struct Request_1408E13C0;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_1408E13C0 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_1408E13C0& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_1408E13C0 LoadNow(const Request_1408E13C0& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }


// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_1408E13C0
{
    Path_1408E13C0 sPath;                   // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1408E13C0 tOnLoaded;           // 0xC0

    Request_1408E13C0(const View_140111C30& t) : sPath(t), nPriority(100) {}
};

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    void reserve(unsigned long long nLength);   // 0x000000014005CEC0
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Path_1402E7800
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    Path_1402E7800(const View_140111C30* pView)
    {
        String_140035890* pString = (String_140035890*)this;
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
    ~Path_1402E7800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    operator const View_140111C30&() const { return *reinterpret_cast<const View_140111C30*>(this); }
};

struct Ds1Cache_1402E7800
{
    int nLoaded;                    // 0x00
    char unk0x04[0x14];
};
extern Ds1Cache_1402E7800 g_0000000141E155A0[6];    // 0x0000000141E155A0
extern View_140111C30 g_00000001419F01A0[6];        // 0x00000001419F01A0
extern void* g_000000014172EE08[];            // 0x000000014172EE08

// Starts loading the act's combined DS1 file unless it is loaded already; the callback keeps the act.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x00000001402E7800
void sub_00000001402E7800(unsigned char nAct)
{
    ParamHold<unsigned char> t_nAct(nAct);
    if (t_nAct.v > 5 || g_0000000141E155A0[t_nAct.v].nLoaded)
    {
        return;
    }

    Path_1402E7800 sPath(&g_00000001419F01A0[t_nAct.v]);
    ((String_140035890*)&sPath)->append("combined_ds1.bin", 16);

    Request_1408E13C0 tRequest(sPath);
    tRequest.tOnLoaded.aWords[0] = (unsigned long long)g_000000014172EE08;
    *(unsigned char*)&tRequest.tOnLoaded.aWords[1] = t_nAct.v;
    GetLoader()->LoadNow(tRequest);
}
