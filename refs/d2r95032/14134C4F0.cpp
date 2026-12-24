// iblis: std:c++17
#include <new>

typedef unsigned long long U64;

extern "C" long long _InterlockedExchangeAdd64(long long volatile* pValue, long long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd64)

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
extern void* g_00000001417FA240[];   // 0x00000001417FA240

struct String_140035890
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, U64 nLength);   // 0x000000014005CDA0

struct Storage_1400781C0 { U64 aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct TextView_14134C4F0
{
    const char* pText;                      // 0x00
    U64 nLength;                            // 0x08
};

struct Text_14134C4F0 : String_140035890
{
    Text_14134C4F0(const char* pText, U64 nLength) { sub_000000014005CDA0(this, pText, nLength); }
    Text_14134C4F0(const Text_14134C4F0& other) { sub_000000014005CDA0(this, other.pData, other.nSize); }
};

struct Function_14134C4F0 : Storage_1400781C0
{
    Function_14134C4F0(const Function_14134C4F0& other)
    {
        aWords[0] = 1;
        sub_00000001400781C0(this, const_cast<Function_14134C4F0*>(&other));
    }
};

struct Owner_134D420;

// What a subscription binds: the owner, its id, a name, a value and the function to run.
struct Task_14134C4F0
{
    Owner_134D420* pOwner;                  // 0x00
    long long nId;                          // 0x08
    Text_14134C4F0 tName;                   // 0x10
    int nValue;                             // 0x38
    Function_14134C4F0 tFunction;           // 0x40

    Task_14134C4F0(Owner_134D420* pOwner, long long nId, const TextView_14134C4F0& tName, int nValue,
                   const Function_14134C4F0& tFunction)
        : pOwner(pOwner), nId(nId), tName(tName.pText, tName.nLength), nValue(nValue), tFunction(tFunction) {}
    Task_14134C4F0(const Task_14134C4F0& other)
        : pOwner(other.pOwner), nId(other.nId), tName(other.tName), nValue(other.nValue), tFunction(other.tFunction) {}
    ~Task_14134C4F0();   // 0x000000014134C490
    // iblis: differs the task's destructor; the verified unit names it as a function taking the object
};

struct CallableBase_14134C4F0
{
    void** pVtbl;                           // 0x00

    CallableBase_14134C4F0() { pVtbl = g_0000000141717548; }
};

struct __declspec(align(16)) Callable_14134C4F0 : CallableBase_14134C4F0
{
    Task_14134C4F0 tTask;                   // 0x08

    Callable_14134C4F0(const Task_14134C4F0& tTask) : tTask(tTask) { pVtbl = g_00000001417FA240; }
};

struct Callback : Storage_1400781C0
{
    Callback(const Callback& source);
    Callback(Task_14134C4F0 tTask)
    {
        aWords[0] = 1;
        void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Callable_14134C4F0), 16);
        if ((void*)pMemory != this)
            aWords[0] = (U64)pMemory | 1;
        new ((void*)pMemory) Callable_14134C4F0(tTask);
    }
};

struct Owner_134D420
{
    char unk0x00[0xB0];
    volatile long long nLastId;                      // 0xB0

    void sub_000000014134D420(Callback value);   // 0x000000014134D420
    long long sub_000000014134C4F0(const TextView_14134C4F0& tName, int nValue,
                                   const Function_14134C4F0& tFunction);
};

// Binds the name, the value and the function to a new id, queues the callable and returns the id.
// 0x000000014134C4F0
long long Owner_134D420::sub_000000014134C4F0(const TextView_14134C4F0& tName, int nValue,
                                              const Function_14134C4F0& tFunction)
{
    long long nOld = _InterlockedExchangeAdd64(&nLastId, 1);
    long long nId = nOld + 1;
    sub_000000014134D420(Callback(Task_14134C4F0(this, nId, tName, nValue, tFunction)));
    return nId;
}
