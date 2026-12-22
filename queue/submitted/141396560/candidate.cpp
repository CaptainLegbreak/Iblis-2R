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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

inline void* AllocPayload_14008F8C0(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    return reinterpret_cast<IAllocator_140674900*>(pAllocator)->Alloc(nSize, 16);
}

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141802938[];   // 0x0000000141802938

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct Payload_140C2D9A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
    ~Payload_140C2D9A0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};

// What the callback captures: its owner and a name.
struct Callable_141396560
{
    void* pTarget;                          // 0x00
    Payload_140C2D9A0 tName;                // 0x08
};

struct FunctionImplBase_141396560
{
    void* pVtbl;                            // 0x00
    FunctionImplBase_141396560() : pVtbl(g_0000000141717548) {}
};
struct FunctionImpl_141396560 : FunctionImplBase_141396560
{
    Callable_141396560 tCallable;           // 0x08
    FunctionImpl_141396560(const Callable_141396560& t) : tCallable(t)
    {
        pVtbl = g_0000000141802938;
    }
};

// The callable a callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_141396560
{
    virtual void Destroy(int bFree);
};

// A type-erased callback: 0x28 bytes of storage, moved by 0x14008F8C0.
struct Callback_141396560
{
    unsigned long long aWords[5];

    explicit Callback_141396560(Callable_141396560 tCallable)
    {
        aWords[0] = 1;
        void* pWhere = (sizeof(FunctionImpl_141396560) <= 0x28) ? (void*)this : AllocPayload_14008F8C0(sizeof(FunctionImpl_141396560));
        if (pWhere != this)
            aWords[0] = (unsigned long long)pWhere | 1;
        ::new (pWhere) FunctionImpl_141396560(tCallable);
    }
    Callback_141396560(Callback_141396560&& tSource)
    {
        aWords[0] = 1;
        sub_000000014008F8C0(aWords, tSource.aWords);
    }
    ~Callback_141396560()
    {
        Reset();
    }
    void Reset()
    {
        Target_141396560* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1)
            ? reinterpret_cast<Target_141396560*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141396560*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline Callback_141396560& MoveAssign(Callback_141396560&& tSource)
    {
        Reset();
        sub_000000014008F8C0(aWords, tSource.aWords);
        return *this;
    }
    Callback_141396560& operator=(const Callable_141396560& tCallable);
};

// Takes a new callable: it is wrapped first, then swapped in.
// 0x0000000141396560
Callback_141396560& Callback_141396560::operator=(const Callable_141396560& tCallable)
{
    Callback_141396560 tNew(tCallable);
    Callback_141396560 tTemp(std::move(tNew));
    tNew.MoveAssign(std::move(*this));
    MoveAssign(std::move(tTemp));
    return *this;
}
