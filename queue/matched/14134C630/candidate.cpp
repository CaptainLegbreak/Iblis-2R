// iblis: std:c++17
#include <new>

typedef unsigned long long U64;

extern "C" long long _InterlockedIncrement64(long long volatile* pValue);
extern "C" long long _InterlockedExchangeAdd64(long long volatile* pValue, long long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd64)
#pragma intrinsic(_InterlockedIncrement64)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(U64 nSize, U64 nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA2A0[];   // 0x00000001417FA2A0

struct String_140035890
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, U64 nLength);   // 0x000000014005CDA0

struct Payload_1413832F0
{
    U64 nValue;                             // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Storage_1400781C0 { U64 aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct TextView_14134C630
{
    const char* pText;                      // 0x00
    U64 nLength;                            // 0x08
};

struct Text_14134C630 : String_140035890
{
    Text_14134C630(const char* pText, U64 nLength) { sub_000000014005CDA0(this, pText, nLength); }
    Text_14134C630(const Text_14134C630& other) { sub_000000014005CDA0(this, other.pData, other.nSize); }
};

struct Function_14134C630 : Storage_1400781C0
{
    Function_14134C630(const Function_14134C630& other)
    {
        aWords[0] = 1;
        sub_00000001400781C0(this, const_cast<Function_14134C630*>(&other));
    }
};

struct Owner_134D420;
struct Owner_14134CA30;
void sub_000000014134CA30(Owner_14134CA30* pTask);   // 0x000000014134CA30

// What a subscription binds: the owner, its id, a name, a payload and the function to run.
struct Task_14134C630
{
    Owner_134D420* pOwner;                  // 0x00
    long long nId;                          // 0x08
    Text_14134C630 tName;                   // 0x10
    Payload_1413832F0 tPayload;             // 0x38
    Function_14134C630 tFunction;           // 0x60

    Task_14134C630(Owner_134D420* pOwner, long long nId, const TextView_14134C630& tName, const Payload_1413832F0& tPayload,
                   const Function_14134C630& tFunction)
        : pOwner(pOwner), nId(nId), tName(tName.pText, tName.nLength), tPayload(tPayload), tFunction(tFunction) {}
    Task_14134C630(const Task_14134C630& other)
        : pOwner(other.pOwner), nId(other.nId), tName(other.tName), tPayload(other.tPayload), tFunction(other.tFunction) {}
    ~Task_14134C630() { sub_000000014134CA30(reinterpret_cast<Owner_14134CA30*>(this)); }
};

inline void* Alloc(U64 nSize, U64 nAlignment) { return sub_0000000140BB4BD0()->Allocate(nSize, nAlignment); }

struct CallableBase_14134C630
{
    void** pVtbl;                           // 0x00

    CallableBase_14134C630() { pVtbl = g_0000000141717548; }
};

struct __declspec(align(16)) Callable_14134C630 : CallableBase_14134C630
{
    Task_14134C630 tTask;                   // 0x08

    Callable_14134C630(const Task_14134C630& tTask) : tTask(tTask) { pVtbl = g_00000001417FA2A0; }
};

struct Callback : Storage_1400781C0
{
    Callback(const Callback& source);
    Callback(Task_14134C630 tTask)
    {
        aWords[0] = 1;
        void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Callable_14134C630), 16);
        if ((void*)pMemory != this)
            aWords[0] = (U64)pMemory | 1;
        new ((void*)pMemory) Callable_14134C630(tTask);
    }
};

struct Id { long long n; };
struct Owner_134D420
{
    char unk0x00[0xB0];
    volatile long long nLastId;                      // 0xB0

    long long NextId() { return _InterlockedIncrement64(&nLastId); }
    void sub_000000014134D420(Callback value);   // 0x000000014134D420
    __forceinline long long Next() { return _InterlockedIncrement64(&nLastId); }
    long long sub_000000014134C630(const TextView_14134C630& tName, const Payload_1413832F0& tPayload,
                                   const Function_14134C630& tFunction);
};

// Binds the name, the payload and the function to a new id, queues the callable and returns the id.
// 0x000000014134C630
long long Owner_134D420::sub_000000014134C630(const TextView_14134C630& tName, const Payload_1413832F0& tPayload,
                                              const Function_14134C630& tFunction)
{
    long long nOld = _InterlockedExchangeAdd64(&nLastId, 1); long long nId = nOld + 1;
    sub_000000014134D420(Callback(Task_14134C630(this, nId, tName, tPayload, tFunction)));
    return nId;
}
