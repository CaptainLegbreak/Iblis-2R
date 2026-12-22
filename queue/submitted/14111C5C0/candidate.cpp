#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0 { unsigned long long aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which nobody uses
struct IPayload { virtual void Destroy(int nFlags); };
// Bit 0 set: the slot holds a pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot : Storage_1400781C0
{
    __forceinline Slot() {}
    __forceinline Slot(const Slot& tOther) { aWords[0] = 1; sub_00000001400781C0(this, const_cast<Slot*>(&tOther)); }
    __forceinline Slot(Slot&& tOther) { aWords[0] = 1; sub_000000014008F8C0(aWords, tOther.aWords); }
};
struct Function : Slot
{
    __forceinline Function(const Function& tOther) : Slot(tOther) {}
    template <class T> __forceinline Function(T tCall, int)
    {
        aWords[0] = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        void* pMemory = pfnAllocate(pAllocator, sizeof(typename T::Impl), 0x10);
        if (pMemory != this)
            aWords[0] = (unsigned long long)pMemory | 1;
        new (pMemory) typename T::Impl(static_cast<T&&>(tCall));
    }
    __forceinline ~Function()
    {
        IPayload* p = (*(const unsigned char*)this & 1) ? (IPayload*)(aWords[0] & ~1ull) : (IPayload*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Array_C2D740;
void sub_0000000140C2D740(Array_C2D740* pArray, unsigned long long nCapacity);   // 0x0000000140C2D740
struct FunctionArray
{
    Function* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(const Function& t)
    {
        if (nSize == nCapacity)
            sub_0000000140C2D740((Array_C2D740*)this, nCapacity + 1);
        new (pData + nSize) Function(t);
        ++nSize;
    }
};
// What has to run on the service's own thread.
struct Service
{
    char pad000[0x3B8];
    _RTL_SRWLOCK tLock;                     // 0x3B8
    FunctionArray tCalls;                   // 0x3C0

    __forceinline void Post(const Function& t)
    {
        AcquireSRWLockExclusive(&tLock);
        tCalls.PushBack(t);
        ReleaseSRWLockExclusive(&tLock);
    }
};
extern void* g_0000000141717548[];   // 0x0000000141717548
struct PayloadBase
{
    const void* const* pVtbl;               // 0x00

    __forceinline PayloadBase() : pVtbl(g_0000000141717548) {}
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String(const String& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
};
struct Object_141114A70;
void sub_0000000141114A70(Object_141114A70* pObject);   // 0x0000000141114A70
// How a call ended.
struct Result
{
    int nCode;                              // 0x00
    String tText;                           // 0x08

    __forceinline Result(const Result& t) : nCode(t.nCode), tText(t.tText) {}
};
extern void* g_00000001417BF250[];   // 0x00000001417BF250
struct Answer_14111C5C0Impl;
// Hands the result to the one who asked.
struct Answer_14111C5C0
{
    typedef Answer_14111C5C0Impl Impl;
    Result tResult;                         // 0x00
    Slot tDone;                             // 0x30

    __forceinline Answer_14111C5C0(const Result& t, const Function& f) : tResult(t), tDone(f) {}
    __forceinline Answer_14111C5C0(Answer_14111C5C0&& t) : tResult(t.tResult), tDone(static_cast<Slot&&>(t.tDone)) {}
    __forceinline ~Answer_14111C5C0() { sub_0000000141114A70((Object_141114A70*)this); }
};
struct Answer_14111C5C0Impl : PayloadBase
{
    Result tResult;                         // 0x08
    Slot tDone;                             // 0x38

    __forceinline Answer_14111C5C0Impl(Answer_14111C5C0&& t) : tResult(t.tResult), tDone(static_cast<Slot&&>(t.tDone)) { pVtbl = g_00000001417BF250; }
};
struct Handler_14111C5C0
{
    char pad00[0x30];
    Function tDone;                         // 0x30
    Service* pService;                      // 0x58

    void sub_000000014111C5C0(const Result& tResult);
};
// 0x000000014111C5C0
void Handler_14111C5C0::sub_000000014111C5C0(const Result& tResult)
{
    Service* const pTo = pService;
    Function tCall(Answer_14111C5C0(tResult, tDone), 0);
    pTo->Post(tCall);
}
