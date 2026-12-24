// iblis: std:c++17
#include <utility>
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

inline void* AllocPayload_14007FF80(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    return reinterpret_cast<IAllocator_140605050*>(pAllocator)->Alloc(nSize, 16);
}

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141715950[];   // 0x0000000141715950

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct Payload_140BB2AB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
    ~Payload_140BB2AB0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};

// What the callback captures: its owner and a name.
struct Callable_141307700
{
    void* pTarget;                          // 0x00
    Payload_140BB2AB0 tName;                // 0x08
};

struct FunctionImplBase_141307700
{
    void* pVtbl;                            // 0x00
    FunctionImplBase_141307700() : pVtbl(g_000000014162B7F8) {}
};
struct FunctionImpl_141307700 : FunctionImplBase_141307700
{
    Callable_141307700 tCallable;           // 0x08
    FunctionImpl_141307700(const Callable_141307700& t) : tCallable(t)
    {
        pVtbl = g_0000000141715950;
    }
};

// The callable a callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_141307700
{
    virtual void Destroy(int bFree);
};

// A type-erased callback: 0x28 bytes of storage, moved by 0x14007FF80.
struct Callback_141307700
{
    unsigned long long aWords[5];

    explicit Callback_141307700(Callable_141307700 tCallable)
    {
        aWords[0] = 1;
        void* pWhere = (sizeof(FunctionImpl_141307700) <= 0x28) ? (void*)this : AllocPayload_14007FF80(sizeof(FunctionImpl_141307700));
        if (pWhere != this)
            aWords[0] = (unsigned long long)pWhere | 1;
        ::new (pWhere) FunctionImpl_141307700(tCallable);
    }
    Callback_141307700(Callback_141307700&& tSource)
    {
        aWords[0] = 1;
        sub_000000014007FF80(aWords, tSource.aWords);
    }
    ~Callback_141307700()
    {
        Reset();
    }
    void Reset()
    {
        Target_141307700* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_141307700*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141307700*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_141307700& MoveAssign(Callback_141307700&& tSource)
    {
        Reset();
        sub_000000014007FF80(aWords, tSource.aWords);
        return *this;
    }
    Callback_141307700& operator=(const Callable_141307700& tCallable);
};

// Takes a new callable: it is wrapped first, then swapped in.
// 0x0000000141307700
Callback_141307700& Callback_141307700::operator=(const Callable_141307700& tCallable)
{
    Callback_141307700 tNew(tCallable);
    Callback_141307700 tTemp(std::move(tNew));
    tNew.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
