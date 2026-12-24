#include <new>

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
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with room for 15 characters in itself; the capacity's top bit marks that room.
struct Path_1412DCCF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Path_1412DCCF0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, nLength);
    }
    ~Path_1412DCCF0()
    {
        if (!(nCapacity & 0x8000000000000000))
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
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0

struct Handler_1412DCCF0
{
    virtual void Destroy(int nFlags);
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417118A0[];   // 0x00000001417118A0

// A blz::function: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Function_1412DCCF0
{
    unsigned long long nTag;                // 0x00
    unsigned long long aInline[4];

    Function_1412DCCF0(const Function_1412DCCF0& tOther) : nTag(1) { sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther); }
    __forceinline ~Function_1412DCCF0()
    {
        Handler_1412DCCF0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1412DCCF0*)(nTag & ~1ULL) : (Handler_1412DCCF0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Loader_1412DCCF0;
// What the completion callback captures: the caller's callback and the loader.
struct Bound_1412DCCF0
{
    Function_1412DCCF0 fnDone;              // 0x00
    Loader_1412DCCF0* pLoader;              // 0x28

    Bound_1412DCCF0(const Function_1412DCCF0& f, Loader_1412DCCF0* p) : fnDone(f), pLoader(p) {}
    Bound_1412DCCF0(const Bound_1412DCCF0& o) : fnDone(o.fnDone), pLoader(o.pLoader) {}
};
struct CallableBase_1412DCCF0
{
    const void* pVtbl;                      // 0x00

    CallableBase_1412DCCF0() : pVtbl(g_000000014162B7F8) {}
};
struct Callable_1412DCCF0 : CallableBase_1412DCCF0
{
    Bound_1412DCCF0 tBound;                 // 0x08

    Callable_1412DCCF0(const Bound_1412DCCF0& t) : tBound(t) { pVtbl = g_00000001417118A0; }
};
// The callback handed to the load, which destroys it.
struct Callback_1412DA410;
struct Job_1412DCCF0
{
    union { unsigned long long nTag; char aAll[40]; };

    Job_1412DCCF0(Bound_1412DCCF0 t)
    {
        nTag = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_1412DCCF0), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_1412DCCF0(t);
    }
};

// Load options: nothing set.
struct Options_1412DA410;
struct NoOptions_1412DCCF0
{
    void* apValue[5];
    bool bSet;

    NoOptions_1412DCCF0() : bSet(false) {}
};

struct Loader_1412DCCF0
{
    void sub_00000001412DB0E0(String_1400357E0* pPath, Options_1412DA410* pOptions, bool bFlag, Callback_1412DA410* pCallback);   // 0x00000001412DB0E0
    void sub_00000001412DCCF0(Function_1412DCCF0 fnDone);
};

// Starts loading /agent; the callback runs when that is done.
// 0x00000001412DCCF0
void Loader_1412DCCF0::sub_00000001412DCCF0(Function_1412DCCF0 fnDone)
{
    sub_00000001412DB0E0((String_1400357E0*)&Path_1412DCCF0("/agent", 6), (Options_1412DA410*)&NoOptions_1412DCCF0(), false,
                         (Callback_1412DA410*)&Job_1412DCCF0(Bound_1412DCCF0(fnDone, this)));
}
