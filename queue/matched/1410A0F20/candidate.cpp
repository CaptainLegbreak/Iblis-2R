#include <new>


// Bit 0 of the first word set: a heap pointer (1 alone is empty); clear: the function object lives in the slot itself.
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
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

struct Session_1410A0F20;
// A function object behind the interface that slots call.

// std::bind(&handler, pSession, _1): the arguments are laid out last one first.
struct Placeholder_1410A0F20 {};
struct Bound_1410A0F20
{
    alignas(8) Placeholder_1410A0F20 tFirst;   // 0x00
    Session_1410A0F20* pSession;               // 0x08
};
struct Binder_1410A0F20
{
    void (*pfn)();                  // 0x00
    Bound_1410A0F20 tBound;         // 0x08

    __forceinline Binder_1410A0F20(void (*p)(), Session_1410A0F20* pOwner) : pfn(p) { tBound.pSession = pOwner; }
    __forceinline Binder_1410A0F20(const Binder_1410A0F20& other) : pfn(other.pfn), tBound(other.tBound) {}
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct PayloadInfo_14007FF80;
struct CallableBase_1410A0F20   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_1410A0F20() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
struct Payload_1410A0F20
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline Payload_1410A0F20() {}
    __forceinline ~Payload_1410A0F20() { ((Slot_14007FF80*)this)->Clear(); }
};
struct FunctionStorage;
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses

struct Registry_1410790B0;
struct Handle_1410790B0;
struct Callback_1410790B0;
Handle_1410790B0* sub_00000001410790B0(Registry_1410790B0* pRegistry, Handle_1410790B0* pResult, Callback_1410790B0* pCallback);   // 0x00000001410790B0
// Registers the callback; holds the function object that removes it.
struct Remover_1410A0F20 : Payload_1410A0F20
{
    __forceinline Remover_1410A0F20(Registry_1410790B0* pRegistry, const Payload_1410A0F20& tCallback) { sub_00000001410790B0(pRegistry, (Handle_1410790B0*)this, (Callback_1410790B0*)&tCallback); }
};

// Keeps what a subscription returned; calling it takes the handler off again.
struct Element_14106FEC0 : Payload_1410A0F20
{
    __forceinline Element_14106FEC0(FunctionStorage* pOther)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, (const unsigned long long*)pOther);
    }
    __forceinline Element_14106FEC0(const Remover_1410A0F20& tRemover)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &tRemover.nValue);
    }
    __forceinline ~Element_14106FEC0()
    {
        Slot_14007FF80* pSlot = (Slot_14007FF80*)this;
        if (pSlot->Get())
        {
            pSlot->Get()->Invoke();
            pSlot->Clear();
        }
    }
};
struct Vector_14106FF30
{
    void PushBack(Element_14106FEC0&& tValue);   // 0x000000014106FF30
};
struct Owner_1410787D0
{
    FunctionStorage* sub_00000001410787D0(FunctionStorage* pOut, Slot_14007FF80& tCallback);   // 0x00000001410787D0
};
struct HashMap_140B95090;
void* sub_0000000140B95090(const HashMap_140B95090* pMap);   // 0x0000000140B95090
struct HashMap_140B95100;
void* sub_0000000140B95100(const HashMap_140B95100* pMap);   // 0x0000000140B95100

void sub_00000001404ABB1C();   // 0x00000001404ABB1C
void sub_00000001404ABB50();   // 0x00000001404ABB50
void sub_00000001404ABB24();   // 0x00000001404ABB24
void sub_00000001404ABB58();   // 0x00000001404ABB58

// One function object behind the payload interface for each handler type.
struct CallableB_1410A0F20 : CallableBase_1410A0F20, Binder_1410A0F20
{
    __forceinline CallableB_1410A0F20(const Binder_1410A0F20& t) : Binder_1410A0F20(t) {}
    void Invoke() override;   // 0x0000000140BBE6D0
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;   // 0x00000001400C5CF0
    void MoveTo(void* pWhere) override;   // 0x0000000140BBE6A0
    void CopyTo(void* pWhere) const override;   // 0x0000000140BBE6A0
};
struct CallableA_1410A0F20 : CallableBase_1410A0F20, Binder_1410A0F20
{
    __forceinline CallableA_1410A0F20(const Binder_1410A0F20& t) : Binder_1410A0F20(t) {}
    void Invoke() override;   // 0x0000000140B96180
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;   // 0x00000001400C5CF0
    void MoveTo(void* pWhere) override;   // 0x0000000140B96150
    void CopyTo(void* pWhere) const override;   // 0x0000000140B96150
};
template <typename C>
struct Handler_1410A0F20 : Payload_1410A0F20
{
    __forceinline Handler_1410A0F20(const Binder_1410A0F20& tFunction) { new (this) C(tFunction); }
};

struct Source_1410A0F20
{
    char aUnknown00[0xB8];
    char* pEvents;                  // 0xB8: event registries of 0x50 bytes each
};
struct Session_1410A0F20
{
    void* p00;                      // 0x00
    Source_1410A0F20* pOwner;       // 0x08
    Vector_14106FF30 tRemovers;     // 0x10

    void Subscribe();
};

// Subscribes four virtual handlers to the events of its owner and keeps the function objects that remove them again.
// 0x00000001410A0F20
void Session_1410A0F20::Subscribe()
{
    char* pEvents = pOwner->pEvents;
    tRemovers.PushBack(Element_14106FEC0(Remover_1410A0F20((Registry_1410790B0*)(pEvents + 0x0), Handler_1410A0F20<CallableA_1410A0F20>(Binder_1410A0F20(&sub_00000001404ABB1C, this)))));
    tRemovers.PushBack(Element_14106FEC0(Remover_1410A0F20((Registry_1410790B0*)(pEvents + 0x50), Handler_1410A0F20<CallableA_1410A0F20>(Binder_1410A0F20(&sub_00000001404ABB50, this)))));
    tRemovers.PushBack(Element_14106FEC0(Remover_1410A0F20((Registry_1410790B0*)(pEvents + 0xA0), Handler_1410A0F20<CallableA_1410A0F20>(Binder_1410A0F20(&sub_00000001404ABB24, this)))));
    {
        Handler_1410A0F20<CallableB_1410A0F20> tCallback(Binder_1410A0F20(&sub_00000001404ABB58, this));
        Payload_1410A0F20 tRemove;
        tRemovers.PushBack(Element_14106FEC0(((Owner_1410787D0*)pEvents)->sub_00000001410787D0((FunctionStorage*)&tRemove, *(Slot_14007FF80*)&tCallback)));
    }
}
