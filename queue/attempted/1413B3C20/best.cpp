#include <xmmintrin.h>
struct PayloadInfo_14008F8C0;
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    Payload_1413832F0() {}
    __forceinline ~Payload_1413832F0() { Clear(); }
    __forceinline IPayload_14008F8C0* Get() { return ((Slot_14008F8C0*)this)->Get(); }
    __forceinline void Clear()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

extern void* g_0000000141804568[];   // 0x0000000141804568
// iblis: differs it is a function object table, an array of function pointers

struct ITarget_1413B5280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};
void sub_0000000141399600();   // 0x0000000141399600

struct IDispatch_1413B3C20
{
    virtual void Slot0();
    virtual void Run(ITarget_1413B5280* pTarget, Payload_1413832F0* pCallback);
};

// The function object: the caller's argument and the object's 0x30 value.
struct Function_1413B3C20
{
    void* pArgument;
    void* pValue;
};
struct Callable_1413B3C20
{
    void** pVtbl;
    Function_1413B3C20 tFunction;
};

struct Dispatcher_1413B3C20
{
    Slot_14008F8C0 tDispatch;               // 0x00
    char unk0x08[0x20];
    void* pValue;                           // 0x28
};

struct Object_1413B3C20
{
    char unk0x00[0x08];
    Dispatcher_1413B3C20 tDispatcher;       // 0x08

    void sub_00000001413B3C20(void** ppArgument, ITarget_1413B5280* pTarget);
};

// Runs the object's dispatcher on the target with a callback that carries the argument and the object's value.
// 0x00000001413B3C20
void Object_1413B3C20::sub_00000001413B3C20(void** ppArgument, ITarget_1413B5280* pTarget)
{
    Dispatcher_1413B3C20* pDispatcher = &tDispatcher;
    void* pArgument = *ppArgument;
    if (!pTarget->Slot4())
        sub_0000000141399600();
    __declspec(align(16)) Function_1413B3C20 tFunction;
    tFunction.pValue = pDispatcher->pValue;
    tFunction.pArgument = pArgument;
    Payload_1413832F0 tCallback;
    Callable_1413B3C20* pCallable = (Callable_1413B3C20*)&tCallback;
    _mm_storeu_ps((float*)&pCallable->tFunction, _mm_load_ps((const float*)&tFunction));
    pCallable->pVtbl = g_0000000141804568;
    ((IDispatch_1413B3C20*)pDispatcher->tDispatch.Get())->Run(pTarget, &tCallback);
}
