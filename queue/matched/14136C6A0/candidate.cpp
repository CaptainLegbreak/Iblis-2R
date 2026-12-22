#include <new>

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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_14136C6A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_14136C6A0(const String_14136C6A0& tOther)
    {
        sub_000000014005CDA0((String_140035890*)this, tOther.pData, tOther.nSize);
    }
};

// An optional string.
struct sub_000000014013FF20_Object
{
    sub_000000014013FF20_Object(sub_000000014013FF20_Object&& other);   // 0x000000014013FF20
    sub_000000014013FF20_Object(const sub_000000014013FF20_Object& other) : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) String_14136C6A0(*reinterpret_cast<const String_14136C6A0*>(other.aStorage));
    }

    alignas(8) unsigned char aStorage[sizeof(String_14136C6A0)];   // 0x00
    bool bEngaged;                                                  // 0x28
};

// A type-erased callable: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Object_000000014136AB00;
void sub_000000014136AB00(Object_000000014136AB00* pThis);   // 0x000000014136AB00

struct Function_14136B6B0;
struct Loader_14136B6B0
{
    void sub_000000014136B6B0(Function_14136B6B0* fnDone);   // 0x000000014136B6B0
};

// What the callback captures.
struct Bound_14136C6A0
{
    Loader_14136B6B0* pLoader;              // 0x00
    String_14136C6A0 tName;                 // 0x08
    sub_000000014013FF20_Object tOptional;  // 0x30
    Payload_1413832F0 fnDone;               // 0x60
    int nMode;                              // 0x88

    Bound_14136C6A0(const Bound_14136C6A0& o)
        : pLoader(o.pLoader), tName(o.tName), tOptional(o.tOptional), fnDone(o.fnDone), nMode(o.nMode) {}
    Bound_14136C6A0(Bound_14136C6A0&& o)
        : pLoader(o.pLoader), tName(o.tName), tOptional(static_cast<sub_000000014013FF20_Object&&>(o.tOptional)), fnDone(o.fnDone), nMode(o.nMode) {}
    ~Bound_14136C6A0() { sub_000000014136AB00((Object_000000014136AB00*)this); }
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FEE60[];   // 0x00000001417FEE60

struct CallableBase_14136C6A0
{
    const void* pVtbl;                      // 0x00

    CallableBase_14136C6A0() : pVtbl(g_0000000141717548) {}
};
struct Callable_14136C6A0 : CallableBase_14136C6A0
{
    Bound_14136C6A0 tBound;                 // 0x08

    Callable_14136C6A0(Bound_14136C6A0&& t) : tBound(static_cast<Bound_14136C6A0&&>(t)) { pVtbl = g_00000001417FEE60; }
};

struct Job_14136C6A0
{
    union { unsigned long long nTag; char aAll[40]; };

    Job_14136C6A0(Bound_14136C6A0 t)
    {
        nTag = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_14136C6A0), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_14136C6A0(static_cast<Bound_14136C6A0&&>(t));
    }
};

// Loads /agent for the captured loader and hands it a copy of this callback's captures.
// 0x000000014136C6A0
void sub_000000014136C6A0(Callable_14136C6A0* pThis)
{
    Loader_14136B6B0* pLoader = pThis->tBound.pLoader;
    pLoader->sub_000000014136B6B0((Function_14136B6B0*)&Job_14136C6A0(pThis->tBound));
}
