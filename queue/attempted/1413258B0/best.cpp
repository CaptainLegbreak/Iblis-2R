#include <xmmintrin.h>
struct PayloadInfo_14007FF80;
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

struct Payload_1412F4B00
{
    unsigned long long nValue;
    char aStorage[32];

    Payload_1412F4B00() {}
    __forceinline ~Payload_1412F4B00() { Clear(); }
    __forceinline IPayload_14007FF80* Get() { return ((Slot_14007FF80*)this)->Get(); }
    __forceinline void Clear()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

extern void* g_0000000141717668[];   // 0x0000000141717668
// iblis: differs it is a function object table, an array of function pointers

struct ITarget_141326F00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};
void sub_000000014130A7A0();   // 0x000000014130A7A0

struct IDispatch_1413258B0
{
    virtual void Slot0();
    virtual void Run(ITarget_141326F00* pTarget, Payload_1412F4B00* pCallback);
};

// The function object: the caller's argument and the object's 0x30 value.
struct Function_1413258B0
{
    void* pArgument;
    void* pValue;
};
struct Callable_1413258B0
{
    void** pVtbl;
    Function_1413258B0 tFunction;
};

struct Dispatcher_1413258B0
{
    Slot_14007FF80 tDispatch;               // 0x00
    char unk0x08[0x20];
    void* pValue;                           // 0x28
};

struct Object_1413258B0
{
    char unk0x00[0x08];
    Dispatcher_1413258B0 tDispatcher;       // 0x08

    void sub_00000001413258B0(void** ppArgument, ITarget_141326F00* pTarget);
};

// Runs the object's dispatcher on the target with a callback that carries the argument and the object's value.
// 0x00000001413258B0
void Object_1413258B0::sub_00000001413258B0(void** ppArgument, ITarget_141326F00* pTarget)
{
    Dispatcher_1413258B0* pDispatcher = &tDispatcher;
    void* pArgument = *ppArgument;
    if (!pTarget->Slot4())
        sub_000000014130A7A0();
    __declspec(align(16)) Function_1413258B0 tFunction;
    tFunction.pValue = pDispatcher->pValue;
    tFunction.pArgument = pArgument;
    Payload_1412F4B00 tCallback;
    Callable_1413258B0* pCallable = (Callable_1413258B0*)&tCallback;
    _mm_storeu_ps((float*)&pCallable->tFunction, _mm_load_ps((const float*)&tFunction));
    pCallable->pVtbl = g_0000000141717668;
    ((IDispatch_1413258B0*)pDispatcher->tDispatch.Get())->Run(pTarget, &tCallback);
}
