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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1412DDE60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1412DDE60(const String_1412DDE60& tOther)
    {
        sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, tOther.nSize);
    }
};

// An optional string.
struct sub_000000014011AB00_Object
{
    sub_000000014011AB00_Object(sub_000000014011AB00_Object&& other);   // 0x000000014011AB00
    sub_000000014011AB00_Object(const sub_000000014011AB00_Object& other) : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) String_1412DDE60(*reinterpret_cast<const String_1412DDE60*>(other.aStorage));
    }

    alignas(8) unsigned char aStorage[sizeof(String_1412DDE60)];   // 0x00
    bool bEngaged;                                                  // 0x28
};

// A type-erased callable: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Object_00000001412DC140;
void sub_00000001412DC140(Object_00000001412DC140* pThis);   // 0x00000001412DC140

struct Function_1412DCCF0;
struct Loader_1412DCCF0
{
    void sub_00000001412DCCF0(Function_1412DCCF0* fnDone);   // 0x00000001412DCCF0
};

// What the callback captures.
struct Bound_1412DDE60
{
    Loader_1412DCCF0* pLoader;              // 0x00
    String_1412DDE60 tName;                 // 0x08
    sub_000000014011AB00_Object tOptional;  // 0x30
    Payload_1412F4B00 fnDone;               // 0x60
    int nMode;                              // 0x88

    Bound_1412DDE60(const Bound_1412DDE60& o)
        : pLoader(o.pLoader), tName(o.tName), tOptional(o.tOptional), fnDone(o.fnDone), nMode(o.nMode) {}
    Bound_1412DDE60(Bound_1412DDE60&& o)
        : pLoader(o.pLoader), tName(o.tName), tOptional(static_cast<sub_000000014011AB00_Object&&>(o.tOptional)), fnDone(o.fnDone), nMode(o.nMode) {}
    ~Bound_1412DDE60() { sub_00000001412DC140((Object_00000001412DC140*)this); }
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711AE0[];   // 0x0000000141711AE0

struct CallableBase_1412DDE60
{
    const void* pVtbl;                      // 0x00

    CallableBase_1412DDE60() : pVtbl(g_000000014162B7F8) {}
};
struct Callable_1412DDE60 : CallableBase_1412DDE60
{
    Bound_1412DDE60 tBound;                 // 0x08

    Callable_1412DDE60(Bound_1412DDE60&& t) : tBound(static_cast<Bound_1412DDE60&&>(t)) { pVtbl = g_0000000141711AE0; }
};

struct Job_1412DDE60
{
    union { unsigned long long nTag; char aAll[40]; };

    Job_1412DDE60(Bound_1412DDE60 t)
    {
        nTag = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_1412DDE60), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_1412DDE60(static_cast<Bound_1412DDE60&&>(t));
    }
};

// Loads /agent for the captured loader and hands it a copy of this callback's captures.
// 0x00000001412DDE60
void sub_00000001412DDE60(Callable_1412DDE60* pThis)
{
    Loader_1412DCCF0* pLoader = pThis->tBound.pLoader;
    pLoader->sub_00000001412DCCF0((Function_1412DCCF0*)&Job_1412DDE60(pThis->tBound));
}
