#include <new>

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
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A string with room for 15 characters in itself; the capacity's top bit marks that room.
struct Path_14136B6B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Path_14136B6B0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    ~Path_14136B6B0()
    {
        if (!(nCapacity & 0x8000000000000000))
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
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0

struct Handler_14136B6B0
{
    virtual void Destroy(int nFlags);
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FECE0[];   // 0x00000001417FECE0

// A blz::function: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Function_14136B6B0
{
    unsigned long long nTag;                // 0x00
    unsigned long long aInline[4];

    Function_14136B6B0(const Function_14136B6B0& tOther) : nTag(1) { sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther); }
    __forceinline ~Function_14136B6B0()
    {
        Handler_14136B6B0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14136B6B0*)(nTag & ~1ULL) : (Handler_14136B6B0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Loader_14136B6B0;
// What the completion callback captures: the caller's callback and the loader.
struct Bound_14136B6B0
{
    Function_14136B6B0 fnDone;              // 0x00
    Loader_14136B6B0* pLoader;              // 0x28

    Bound_14136B6B0(const Function_14136B6B0& f, Loader_14136B6B0* p) : fnDone(f), pLoader(p) {}
    Bound_14136B6B0(const Bound_14136B6B0& o) : fnDone(o.fnDone), pLoader(o.pLoader) {}
};
struct CallableBase_14136B6B0
{
    const void* pVtbl;                      // 0x00

    CallableBase_14136B6B0() : pVtbl(g_0000000141717548) {}
};
struct Callable_14136B6B0 : CallableBase_14136B6B0
{
    Bound_14136B6B0 tBound;                 // 0x08

    Callable_14136B6B0(const Bound_14136B6B0& t) : tBound(t) { pVtbl = g_00000001417FECE0; }
};
// The callback handed to the load, which destroys it.
struct Callback_1413692B0;
struct Job_14136B6B0
{
    union { unsigned long long nTag; char aAll[40]; };

    Job_14136B6B0(Bound_14136B6B0 t)
    {
        nTag = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_14136B6B0), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_14136B6B0(t);
    }
};

// Load options: nothing set.
struct Options_1413692B0;
struct NoOptions_14136B6B0
{
    void* apValue[5];
    bool bSet;

    NoOptions_14136B6B0() : bSet(false) {}
};

struct Loader_14136B6B0
{
    void sub_0000000141369AB0(String_140035890* pPath, Options_1413692B0* pOptions, bool bFlag, Callback_1413692B0* pCallback);   // 0x0000000141369AB0
    void sub_000000014136B6B0(Function_14136B6B0 fnDone);
};

// Starts loading /agent; the callback runs when that is done.
// 0x000000014136B6B0
void Loader_14136B6B0::sub_000000014136B6B0(Function_14136B6B0 fnDone)
{
    sub_0000000141369AB0((String_140035890*)&Path_14136B6B0("/agent", 6), (Options_1413692B0*)&NoOptions_14136B6B0(), false,
                         (Callback_1413692B0*)&Job_14136B6B0(Bound_14136B6B0(fnDone, this)));
}
