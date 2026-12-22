#include <new>
#include <intrin.h>

using U64 = unsigned long long;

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

struct Storage_1400781C0 { U64 aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0*, Storage_1400781C0*);   // 0x00000001400781C0

// A string built from a pointer and a length.
struct String_14134C350
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_14134C350(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    String_14134C350(const String_14134C350& t)
    {
        sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize);
    }
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Callback : Storage_1400781C0
{
    Callback(const Callback& source)
    {
        aWords[0] = 1;
        sub_00000001400781C0(this, const_cast<Callback*>(&source));
    }
    template <class T> Callback(T t);
};

struct Owner_134D420;

// What the handler runs: the owner, the handler's id, its name, a value and the callback to forward to.
struct Lambda_14134C350
{
    Owner_134D420* pOwner;                  // 0x00
    U64 nId;                                // 0x08
    String_14134C350 tName;                 // 0x10
    int nValue;                             // 0x38
    Callback tCallback;                     // 0x40

    Lambda_14134C350(Owner_134D420* pO, U64 n, const char* pText, unsigned long long nLength, int nV, const Callback& tC)
        : pOwner(pO), nId(n), tName(pText, nLength), nValue(nV), tCallback(tC)
    {
    }
    Lambda_14134C350(const Lambda_14134C350& t)
        : pOwner(t.pOwner), nId(t.nId), tName(t.tName), nValue(t.nValue), tCallback(t.tCallback)
    {
    }
    ~Lambda_14134C350();   // 0x000000014134C490
    // iblis: differs the lambda's destructor; the verified unit names it as a function taking the object
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA1E0[];   // 0x00000001417FA1E0

struct CallableBase_14134C350
{
    void** pVtbl;                           // 0x00

    CallableBase_14134C350() : pVtbl(g_0000000141717548) {}
};

struct Callable_14134C350 : CallableBase_14134C350
{
    Lambda_14134C350 tLambda;               // 0x08

    Callable_14134C350(const Lambda_14134C350& t) : tLambda(t)
    {
        pVtbl = g_00000001417FA1E0;
    }
};

template <class T> inline Callback::Callback(T t)
{
    aWords[0] = 1;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* pMemory = pAllocator->Allocate(sizeof(Callable_14134C350), 16);
    if (pMemory != this)
        aWords[0] = (U64)pMemory | 1;
    new (pMemory) Callable_14134C350(t);
}

struct StringView_14134C350
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Owner_134D420
{
    char prefix[0xB0];
    volatile long long nLastId;             // 0xB0

    void sub_000000014134D420(Callback value);   // 0x000000014134D420
    U64 sub_000000014134C350(StringView_14134C350 tName, int nValue, const Callback& tCallback);
};

// Adds a handler that forwards to the callback with this owner, a new id, the name and the value; returns the id.
// 0x000000014134C350
U64 Owner_134D420::sub_000000014134C350(StringView_14134C350 tName, int nValue, const Callback& tCallback)
{
    U64 nId = _InterlockedIncrement64(&nLastId);
    sub_000000014134D420(Callback(Lambda_14134C350(this, nId, tName.pData, tName.nSize, nValue, tCallback)));
    return nId;
}
