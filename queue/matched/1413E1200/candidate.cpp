#include <new>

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
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses

// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap.
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250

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

inline void* AllocPayload_14008F8C0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    Payload_1413832F0() {}
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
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
    __forceinline void Assign(void** pVtbl)
    {
        Payload_1413832F0 tNew;
        *(void***)&tNew = pVtbl;
        Clear();
        sub_000000014008F8C0(&nValue, &tNew.nValue);
    }
};

// The function objects' tables.
extern void* g_00000001418078C0[];   // 0x00000001418078C0
extern void* g_0000000141807770[];   // 0x0000000141807770
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_00000001418075F0[];   // 0x00000001418075F0
// iblis: differs it is a function object table, an array of function pointers

// The function object that calls the caller's handler.
struct Handler_1413B5280
{
    Payload_1413832F0 tHandler;

    __forceinline Handler_1413B5280(const Payload_1413832F0& other) : tHandler(other) {}
};
struct CallableBase_1413B5280
{
    void** pVtbl;                           // 0x00
    __forceinline CallableBase_1413B5280() : pVtbl(g_0000000141717548) {}
};
struct HandlerCallable_1413B5280 : CallableBase_1413B5280
{
    Handler_1413B5280 tFunction;            // 0x08

    __forceinline HandlerCallable_1413B5280(const Handler_1413B5280& other) : tFunction(other) { pVtbl = (void**)g_00000001418075F0; }
};

struct NewPayload_1413B5280 : Payload_1413832F0
{
    __forceinline NewPayload_1413B5280(Handler_1413B5280 tFunction)
    {
        nValue = 1;
        void* pWhere = AllocPayload_14008F8C0(sizeof(HandlerCallable_1413B5280));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) HandlerCallable_1413B5280(tFunction);
    }
};
__forceinline void SwapIn_1413B5280(Payload_1413832F0* pSlot, const Handler_1413B5280& tFunction)
{
    NewPayload_1413B5280 tNew(tFunction);
    sub_000000014111A250((PayloadSlot_14111A250*)&tNew, (PayloadSlot_14111A250*)pSlot);
}

struct ITarget_1413B5280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};
void sub_0000000141399600();   // 0x0000000141399600

struct Object_1413B5280
{
    char unk0x00[0x10];
    ITarget_1413B5280* pTarget;             // 0x10
    Payload_1413832F0 tCallback18;          // 0x18
    Payload_1413832F0 tCallback40;          // 0x40
    char unk0x68[0x50];
    Payload_1413832F0 tCallbackB8;          // 0xB8
};

// Installs the object's callbacks; the last one calls tHandler, when there is one.
// 0x00000001413E1200
void sub_00000001413E1200(Object_1413B5280* pThis, Payload_1413832F0& tHandler)
{
    if (!pThis->pTarget->Slot4())
        sub_0000000141399600();
    pThis->tCallback18.Assign(g_00000001418078C0);
    pThis->tCallback40.Assign(g_0000000141807770);
    if (tHandler.Get())
    {
        Handler_1413B5280 tFunction(tHandler);
        SwapIn_1413B5280(&pThis->tCallbackB8, tFunction);
    }
}
