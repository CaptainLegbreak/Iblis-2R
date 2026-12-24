#include <new>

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
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00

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

inline void* AllocPayload_14007FF80(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct Payload_1412F4B00
{
    unsigned long long nValue;
    char aStorage[32];

    Payload_1412F4B00() {}
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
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
    __forceinline void Assign(void** pVtbl)
    {
        Payload_1412F4B00 tNew;
        *(void***)&tNew = pVtbl;
        Clear();
        sub_000000014007FF80(&nValue, &tNew.nValue);
    }
};

// The function objects' tables.
extern void* g_0000000141717AA8[];   // 0x0000000141717AA8
extern void* g_0000000141717A48[];   // 0x0000000141717A48
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417179B8[];   // 0x00000001417179B8

// The function object that calls the caller's handler.
struct Handler_141326F00
{
    Payload_1412F4B00 tHandler;

    __forceinline Handler_141326F00(const Payload_1412F4B00& other) : tHandler(other) {}
};
struct CallableBase_141326F00
{
    void** pVtbl;                           // 0x00
    __forceinline CallableBase_141326F00() : pVtbl(g_000000014162B7F8) {}
};
struct HandlerCallable_141326F00 : CallableBase_141326F00
{
    Handler_141326F00 tFunction;            // 0x08

    __forceinline HandlerCallable_141326F00(const Handler_141326F00& other) : tFunction(other) { pVtbl = g_00000001417179B8; }
};

struct NewPayload_141326F00 : Payload_1412F4B00
{
    __forceinline NewPayload_141326F00(Handler_141326F00 tFunction)
    {
        nValue = 1;
        void* pWhere = AllocPayload_14007FF80(sizeof(HandlerCallable_141326F00));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) HandlerCallable_141326F00(tFunction);
    }
};
__forceinline void SwapIn_141326F00(Payload_1412F4B00* pSlot, const Handler_141326F00& tFunction)
{
    NewPayload_141326F00 tNew(tFunction);
    sub_0000000141095C00((PayloadSlot_141095C00*)&tNew, (PayloadSlot_141095C00*)pSlot);
}

struct ITarget_141326F00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};
void sub_000000014130A7A0();   // 0x000000014130A7A0

struct Object_141326F00
{
    char unk0x00[0x10];
    ITarget_141326F00* pTarget;             // 0x10
    Payload_1412F4B00 tCallback18;          // 0x18
    Payload_1412F4B00 tCallback40;          // 0x40
    char unk0x68[0x50];
    Payload_1412F4B00 tCallbackB8;          // 0xB8
};

// Installs the object's callbacks; the last one calls tHandler, when there is one.
// 0x0000000141326F00
void sub_0000000141326F00(Object_141326F00* pThis, Payload_1412F4B00& tHandler)
{
    if (!pThis->pTarget->Slot4())
        sub_000000014130A7A0();
    pThis->tCallback18.Assign(g_0000000141717AA8);
    pThis->tCallback40.Assign(g_0000000141717A48);
    if (tHandler.Get())
    {
        Handler_141326F00 tFunction(tHandler);
        SwapIn_141326F00(&pThis->tCallbackB8, tFunction);
    }
}
