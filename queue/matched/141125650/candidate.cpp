#include <new>


// Bit 0 of the first word set: a heap pointer (1 alone is empty); clear: the function object lives in the slot itself.
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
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

struct Session_141125650;
// A function object behind the interface that slots call.

// std::bind(&handler, pSession, _1): the arguments are laid out last one first.
struct Placeholder_141125650 {};
struct Bound_141125650
{
    alignas(8) Placeholder_141125650 tFirst;   // 0x00
    Session_141125650* pSession;               // 0x08
};
struct Binder_141125650
{
    void (*pfn)();                  // 0x00
    Bound_141125650 tBound;         // 0x08

    __forceinline Binder_141125650(void (*p)(), Session_141125650* pOwner) : pfn(p) { tBound.pSession = pOwner; }
    __forceinline Binder_141125650(const Binder_141125650& other) : pfn(other.pfn), tBound(other.tBound) {}
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct PayloadInfo_14008F8C0;
struct CallableBase_141125650   // vtable 0x0000000141717548
{
    __forceinline CallableBase_141125650() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
struct Payload_141125650
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline Payload_141125650() {}
    __forceinline ~Payload_141125650() { ((Slot_14008F8C0*)this)->Clear(); }
};
struct FunctionStorage;
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses

struct Registry_1410FD550;
struct Handle_1410FD550;
struct Callback_1410FD550;
Handle_1410FD550* sub_00000001410FD550(Registry_1410FD550* pRegistry, Handle_1410FD550* pResult, Callback_1410FD550* pCallback);   // 0x00000001410FD550
// Registers the callback; holds the function object that removes it.
struct Remover_141125650 : Payload_141125650
{
    __forceinline Remover_141125650(Registry_1410FD550* pRegistry, const Payload_141125650& tCallback) { sub_00000001410FD550(pRegistry, (Handle_1410FD550*)this, (Callback_1410FD550*)&tCallback); }
};

// Keeps what a subscription returned; calling it takes the handler off again.
struct Element_1410F41A0 : Payload_141125650
{
    __forceinline Element_1410F41A0(FunctionStorage* pOther)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, (const unsigned long long*)pOther);
    }
    __forceinline Element_1410F41A0(const Remover_141125650& tRemover)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &tRemover.nValue);
    }
    __forceinline ~Element_1410F41A0()
    {
        Slot_14008F8C0* pSlot = (Slot_14008F8C0*)this;
        if (pSlot->Get())
        {
            pSlot->Get()->Invoke();
            pSlot->Clear();
        }
    }
};
struct Vector_1410F4210
{
    void PushBack(Element_1410F41A0&& tValue);   // 0x00000001410F4210
};
struct Owner_1410FCC70
{
    FunctionStorage* sub_00000001410FCC70(FunctionStorage* pOut, Slot_14008F8C0& tCallback);   // 0x00000001410FCC70
};
struct HashMap_140C0FD50;
void* sub_0000000140C0FD50(const HashMap_140C0FD50* pMap);   // 0x0000000140C0FD50
struct HashMap_140C0FDC0;
void* sub_0000000140C0FDC0(const HashMap_140C0FDC0* pMap);   // 0x0000000140C0FDC0

void sub_0000000140519EAC();   // 0x0000000140519EAC
void sub_0000000140519EE0();   // 0x0000000140519EE0
void sub_0000000140519EB4();   // 0x0000000140519EB4
void sub_0000000140519EE8();   // 0x0000000140519EE8

// One function object behind the payload interface for each handler type.
struct CallableB_141125650 : CallableBase_141125650, Binder_141125650
{
    __forceinline CallableB_141125650(const Binder_141125650& t) : Binder_141125650(t) {}
    void Invoke() override;   // 0x0000000140C39700
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;   // 0x00000001400DD500
    void MoveTo(void* pWhere) override;   // 0x0000000140C396D0
    void CopyTo(void* pWhere) const override;   // 0x0000000140C396D0
};
struct CallableA_141125650 : CallableBase_141125650, Binder_141125650
{
    __forceinline CallableA_141125650(const Binder_141125650& t) : Binder_141125650(t) {}
    void Invoke() override;   // 0x0000000140C10E40
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;   // 0x00000001400DD500
    void MoveTo(void* pWhere) override;   // 0x0000000140C10E10
    void CopyTo(void* pWhere) const override;   // 0x0000000140C10E10
};
template <typename C>
struct Handler_141125650 : Payload_141125650
{
    __forceinline Handler_141125650(const Binder_141125650& tFunction) { new (this) C(tFunction); }
};

struct Source_141125650
{
    char aUnknown00[0xB8];
    char* pEvents;                  // 0xB8: event registries of 0x50 bytes each
};
struct Session_141125650
{
    void* p00;                      // 0x00
    Source_141125650* pOwner;       // 0x08
    Vector_1410F4210 tRemovers;     // 0x10

    void Subscribe();
};

// Subscribes four virtual handlers to the events of its owner and keeps the function objects that remove them again.
// 0x0000000141125650
void Session_141125650::Subscribe()
{
    char* pEvents = pOwner->pEvents;
    tRemovers.PushBack(Element_1410F41A0(Remover_141125650((Registry_1410FD550*)(pEvents + 0x0), Handler_141125650<CallableA_141125650>(Binder_141125650(&sub_0000000140519EAC, this)))));
    tRemovers.PushBack(Element_1410F41A0(Remover_141125650((Registry_1410FD550*)(pEvents + 0x50), Handler_141125650<CallableA_141125650>(Binder_141125650(&sub_0000000140519EE0, this)))));
    tRemovers.PushBack(Element_1410F41A0(Remover_141125650((Registry_1410FD550*)(pEvents + 0xA0), Handler_141125650<CallableA_141125650>(Binder_141125650(&sub_0000000140519EB4, this)))));
    {
        Handler_141125650<CallableB_141125650> tCallback(Binder_141125650(&sub_0000000140519EE8, this));
        Payload_141125650 tRemove;
        tRemovers.PushBack(Element_1410F41A0(((Owner_1410FCC70*)pEvents)->sub_00000001410FCC70((FunctionStorage*)&tRemove, *(Slot_14008F8C0*)&tCallback)));
    }
}
