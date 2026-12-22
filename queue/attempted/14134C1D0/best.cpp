#include <new>
#include <intrin.h>
using U64 = unsigned long long;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(U64 nSize, U64 nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, U64 nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char* pBuffer0;                         // 0x18
    char* pBuffer1;                         // 0x20

    String_140035890(const char* pText, U64 nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
};

struct StringView_14134C1D0
{
    const char* pText;                      // 0x00
    U64 nLength;                            // 0x08
};

struct Storage_1400781C0 { U64 nTag; void* p08; void* p10; void* p18; void* p20; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0

struct Callback_14134C1D0 : Storage_1400781C0
{
    Callback_14134C1D0(const Callback_14134C1D0& tOther)
    {
        nTag = 1;
        sub_00000001400781C0(this, const_cast<Callback_14134C1D0*>(&tOther));
    }
    explicit Callback_14134C1D0(struct Lambda_14134C1D0 t);
};

struct StringView_14134C1D0;
struct Owner_14134C1D0;
struct Lambda_14134C1D0
{
    Owner_14134C1D0* pThis;                 // 0x00
    U64 nId;                                // 0x08
    String_140035890 sName;                 // 0x10
    Callback_14134C1D0 tCallback;           // 0x38

    Lambda_14134C1D0(Owner_14134C1D0* p, U64 n, const StringView_14134C1D0& tName, const Callback_14134C1D0& tCb)
        : pThis(p), nId(n), sName(tName.pText, tName.nLength), tCallback(tCb) {}
    Lambda_14134C1D0(const Lambda_14134C1D0&) = default;
    ~Lambda_14134C1D0();
};

struct Owner_14134C2F0;
void sub_000000014134C2F0(Owner_14134C2F0* pLambda);   // 0x000000014134C2F0
inline Lambda_14134C1D0::~Lambda_14134C1D0() { sub_000000014134C2F0((Owner_14134C2F0*)this); }

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA0E8[];   // 0x00000001417FA0E8

struct CallableBase_14134C1D0
{
    void** pVtbl;                           // 0x00

    CallableBase_14134C1D0() : pVtbl(g_0000000141717548) {}
};

struct Callable_14134C1D0 : CallableBase_14134C1D0
{
    Lambda_14134C1D0 tLambda;               // 0x08

    Callable_14134C1D0(const Lambda_14134C1D0& t) : tLambda(t)
    {
        pVtbl = g_00000001417FA0E8;
    }
};

inline Callback_14134C1D0::Callback_14134C1D0(Lambda_14134C1D0 t)
{
    nTag = 1;
    void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Callable_14134C1D0), 16);
    if (pMemory != this)
        nTag = (U64)pMemory | 1;
    new (pMemory) Callable_14134C1D0(t);
}

struct Owner_14134C1D0
{
    char pad000[0xB0];
    volatile long long nNextId;             // 0xB0

    void sub_000000014134D420(Callback_14134C1D0 tCallback);
    __forceinline Callback_14134C1D0 Wrap(U64 nId, const StringView_14134C1D0& tName, const Callback_14134C1D0& tCallback)
    {
        Lambda_14134C1D0 tLambda(this, nId, tName, tCallback);
        return Callback_14134C1D0(tLambda);
    }
    U64 sub_000000014134C1D0(StringView_14134C1D0 tName, const Callback_14134C1D0& tCallback);
};

// Registers a named callback under the next id and returns that id.
// 0x000000014134C1D0
U64 Owner_14134C1D0::sub_000000014134C1D0(StringView_14134C1D0 tName, const Callback_14134C1D0& tCallback)
{
    U64 nId = _InterlockedIncrement64(&nNextId);
    sub_000000014134D420(Callback_14134C1D0(Lambda_14134C1D0(this, nId, tName, tCallback)));
    return nId;
}
