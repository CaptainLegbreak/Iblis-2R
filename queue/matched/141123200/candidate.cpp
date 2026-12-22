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

struct Session_141123200;
// A function object behind the interface that slots call.

// std::bind(&handler, pSession, _1): the arguments are laid out last one first.
struct Placeholder_141123200 {};
struct Bound_141123200
{
    alignas(8) Placeholder_141123200 tFirst;   // 0x00
    Session_141123200* pSession;               // 0x08
};
struct Binder_141123200
{
    void (*pfn)();                  // 0x00
    Bound_141123200 tBound;         // 0x08

    __forceinline Binder_141123200(void (*p)(), Session_141123200* pOwner) : pfn(p) { tBound.pSession = pOwner; }
    __forceinline Binder_141123200(const Binder_141123200& other) : pfn(other.pfn), tBound(other.tBound) {}
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct PayloadInfo_14008F8C0;
struct CallableBase_141123200   // vtable 0x0000000141717548
{
    __forceinline CallableBase_141123200() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
struct Payload_141123200
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline Payload_141123200() {}
    __forceinline ~Payload_141123200() { ((Slot_14008F8C0*)this)->Clear(); }
};
struct FunctionStorage;
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses

// Keeps what a subscription returned; calling it takes the handler off again.
struct Element_1410F41A0 : Payload_141123200
{
    __forceinline Element_1410F41A0(FunctionStorage* pOther)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, (const unsigned long long*)pOther);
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
struct Owner_1410EB6D0
{
    FunctionStorage* sub_00000001410EB6D0(FunctionStorage* pOut, Slot_14008F8C0& tCallback);   // 0x00000001410EB6D0
};
struct Owner_1410EF6F0
{
    FunctionStorage* sub_00000001410EF6F0(FunctionStorage* pOut, Slot_14008F8C0& tCallback);   // 0x00000001410EF6F0
};
struct Owner_1410EF800
{
    FunctionStorage* sub_00000001410EF800(FunctionStorage* pOut, Slot_14008F8C0& tCallback);   // 0x00000001410EF800
};
struct HashMap_140C0FD50;
void* sub_0000000140C0FD50(const HashMap_140C0FD50* pMap);   // 0x0000000140C0FD50
struct HashMap_140C0FDC0;
void* sub_0000000140C0FDC0(const HashMap_140C0FDC0* pMap);   // 0x0000000140C0FDC0

void sub_0000000141124440();   // 0x0000000141124440
void sub_00000001411247B0();   // 0x00000001411247B0
void sub_0000000141124B10();   // 0x0000000141124B10

// One function object behind the payload interface for each handler.
struct Callable_141124440 : CallableBase_141123200, Binder_141123200
{
    __forceinline Callable_141124440(const Binder_141123200& t) : Binder_141123200(t) {}
    void Invoke() override;   // 0x00000001410F9BB0
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;   // 0x00000001400DD500
    void MoveTo(void* pWhere) override;   // 0x00000001410F9B80
    void CopyTo(void* pWhere) const override;   // 0x00000001410F9B80
};
struct Callable_1411247B0 : CallableBase_141123200, Binder_141123200
{
    __forceinline Callable_1411247B0(const Binder_141123200& t) : Binder_141123200(t) {}
    void Invoke() override;   // 0x00000001400DD520
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;   // 0x00000001400DD500
    void MoveTo(void* pWhere) override;   // 0x00000001404D5C50
    void CopyTo(void* pWhere) const override;   // 0x00000001404D5C50
};
struct Callable_141124B10 : CallableBase_141123200, Binder_141123200
{
    __forceinline Callable_141124B10(const Binder_141123200& t) : Binder_141123200(t) {}
    void Invoke() override;   // 0x00000001400DD520
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;   // 0x00000001400DD500
    void MoveTo(void* pWhere) override;   // 0x00000001404D5C50
    void CopyTo(void* pWhere) const override;   // 0x00000001404D5C50
};
template <typename C>
struct Handler_141123200 : Payload_141123200
{
    __forceinline Handler_141123200(const Binder_141123200& tFunction) { new (this) C(tFunction); }
};

struct Session_141123200
{
    void* p00;                      // 0x00
    void* pServices;                // 0x08
    char aUnknown10[0x430];
    Vector_1410F4210 tRemovers;     // 0x440

    void Subscribe();
};

// Subscribes the three event handlers and keeps the function objects that remove them again.
// 0x0000000141123200
void Session_141123200::Subscribe()
{
    void* pFirst = sub_0000000140C0FD50((const HashMap_140C0FD50*)pServices);
    {
        Handler_141123200<Callable_141124440> tCallback(Binder_141123200(&sub_0000000141124440, this));
        Payload_141123200 tRemove;
        tRemovers.PushBack(Element_1410F41A0(((Owner_1410EB6D0*)pFirst)->sub_00000001410EB6D0((FunctionStorage*)&tRemove, *(Slot_14008F8C0*)&tCallback)));
    }
    void* pSecond = sub_0000000140C0FDC0((const HashMap_140C0FDC0*)pServices);
    {
        Handler_141123200<Callable_1411247B0> tCallback(Binder_141123200(&sub_00000001411247B0, this));
        Payload_141123200 tRemove;
        tRemovers.PushBack(Element_1410F41A0(((Owner_1410EF6F0*)pSecond)->sub_00000001410EF6F0((FunctionStorage*)&tRemove, *(Slot_14008F8C0*)&tCallback)));
    }
    {
        Handler_141123200<Callable_141124B10> tCallback(Binder_141123200(&sub_0000000141124B10, this));
        Payload_141123200 tRemove;
        tRemovers.PushBack(Element_1410F41A0(((Owner_1410EF800*)pSecond)->sub_00000001410EF800((FunctionStorage*)&tRemove, *(Slot_14008F8C0*)&tCallback)));
    }
}
