// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417929D8[];   // 0x00000001417929D8

class Target_140C80A20
{
public:
    virtual void Destroy(int nFlags);
};

// Storage of 0x28 bytes: the object itself, or a heap pointer to it with the low bit set (1 alone is empty).
struct Storage_1400781C0
{
    unsigned long long aWords[5];

    Target_140C80A20* Get()
    {
        return (*(unsigned char*)this & 1) ? (Target_140C80A20*)(aWords[0] & ~1ULL) : (Target_140C80A20*)this;
    }
    ~Storage_1400781C0()
    {
        if (Target_140C80A20* pTarget = Get())
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Value_140C80E20
{
    unsigned long long nType;               // 0x00
    Storage_1400781C0 tStorage;             // 0x08

    Value_140C80E20(const Value_140C80E20& other);   // 0x0000000140C80E20
};

// The callable that holds the copied value, on the heap.
struct Impl_140C80A20
{
    void** pVtbl;                           // 0x00
    unsigned long long nType;               // 0x08
    unsigned long long tStorage[5];         // 0x10
};

struct String_140035890 { char* pData; unsigned long long nSize, nCapacity; char aBuffer[16]; };
struct Array_6818C0
{
    String_140035890* data; String_140035890* end; String_140035890* last;
    Array_6818C0() { data = nullptr; end = nullptr; last = nullptr; }
};
void sub_00000001406818C0(Array_6818C0* p, const String_140035890* begin, const String_140035890* end);   // 0x00000001406818C0

struct Key_140C80A20 { int nValue; ~Key_140C80A20() {} };
struct Data_140C80A20 { void* pValue; ~Data_140C80A20() {} };

typedef void (*Fn_140C80A20)(void* pContext, int nKey, const Data_140C80A20& tData, Array_6818C0* pArgs, Storage_1400781C0* pCallback);

struct Owner_140C80A20
{
    void* pUnknown00;                       // 0x00
    Fn_140C80A20 pfnCall;                   // 0x08
    Value_140C80E20 tValue;                 // 0x10
    unsigned char aUnknown40[0x18];         // 0x40
    void* pContext;                         // 0x58
};

struct Strings_140C80A20 { const String_140035890* pData; long long nSize; };

// A callable built from a value: always on the heap, since the holder needs 0x38 bytes.
struct Callback_140C80A20
{
    Storage_1400781C0 tStorage;

    Callback_140C80A20(Value_140C80E20 tValue)
    {
        tStorage.aWords[0] = 1;
        Impl_140C80A20* pImpl = (Impl_140C80A20*)sub_0000000140BB4BD0()->Allocate(0x38, 0x10);
        if ((void*)pImpl != (void*)&tStorage)
            tStorage.aWords[0] = (unsigned long long)pImpl | 1;
        pImpl->pVtbl = g_0000000141717548;
        pImpl->nType = tValue.nType;
        sub_000000014006B8F0(pImpl->tStorage, tValue.tStorage.aWords);
        pImpl->pVtbl = g_00000001417929D8;
    }
};

// 0x0000000140C80A20
void sub_0000000140C80A20(Owner_140C80A20* pOwner, Key_140C80A20 tKey, Data_140C80A20 tData, const Strings_140C80A20* pStrings)
{
    void* pContext = pOwner->pContext;
    Fn_140C80A20 pfnCall = pOwner->pfnCall;
    Callback_140C80A20 tCallback(Value_140C80E20(pOwner->tValue));
    Array_6818C0 tArgs;
    sub_00000001406818C0(&tArgs, pStrings->pData, pStrings->pData + pStrings->nSize);
    pfnCall(pContext, tKey.nValue, tData, &tArgs, &tCallback.tStorage);
}
