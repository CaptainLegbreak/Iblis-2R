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

struct Session_14108DD40;
// A function object behind the interface that slots call.

// std::bind(&handler, pSession, _1): the arguments are laid out last one first.
struct Placeholder_14108DD40 {};
struct Bound_14108DD40
{
    alignas(8) Placeholder_14108DD40 tFirst;   // 0x00
    Session_14108DD40* pSession;               // 0x08
};
struct Binder_14108DD40
{
    void (*pfn)();                  // 0x00
    Bound_14108DD40 tBound;         // 0x08

    __forceinline Binder_14108DD40(void (*p)(), Session_14108DD40* pOwner) : pfn(p) { tBound.pSession = pOwner; }
    __forceinline Binder_14108DD40(const Binder_14108DD40& other) : pfn(other.pfn), tBound(other.tBound) {}
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct PayloadInfo_14007FF80;
struct CallableBase_14108DD40   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_14108DD40() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
struct Payload_14108DD40
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline Payload_14108DD40() {}
    __forceinline ~Payload_14108DD40() { ((Slot_14007FF80*)this)->Clear(); }
};
struct FunctionStorage;
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses

// Keeps what a subscription returned; calling it takes the handler off again.
struct Element_14106FEC0 : Payload_14108DD40
{
    __forceinline Element_14106FEC0(FunctionStorage* pOther)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, (const unsigned long long*)pOther);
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
struct Owner_141067400
{
    FunctionStorage* sub_0000000141067400(FunctionStorage* pOut, Slot_14007FF80& tCallback);   // 0x0000000141067400
};
struct Owner_141067510
{
    FunctionStorage* sub_0000000141067510(FunctionStorage* pOut, Slot_14007FF80& tCallback);   // 0x0000000141067510
};
struct Owner_14106B410
{
    FunctionStorage* sub_000000014106B410(FunctionStorage* pOut, Slot_14007FF80& tCallback);   // 0x000000014106B410
};
struct Owner_14106B520
{
    FunctionStorage* sub_000000014106B520(FunctionStorage* pOut, Slot_14007FF80& tCallback);   // 0x000000014106B520
};
struct HashMap_140B95090;
void* sub_0000000140B95090(const HashMap_140B95090* pMap);   // 0x0000000140B95090
struct HashMap_140B95100;
void* sub_0000000140B95100(const HashMap_140B95100* pMap);   // 0x0000000140B95100

struct Owner_141093BF0;
struct Source_141093BF0;
void sub_0000000141093BF0(Owner_141093BF0* pOwner, const Source_141093BF0* pSource);   // 0x0000000141093BF0
struct Owner_141093CB0;
struct Source_141093CB0;
void sub_0000000141093CB0(Owner_141093CB0* pOwner, Source_141093CB0* pSource);   // 0x0000000141093CB0
void sub_0000000141093CF0();   // 0x0000000141093CF0
void sub_0000000141094070();   // 0x0000000141094070

// One function object behind the payload interface for each handler.
struct Callable_141093BF0 : CallableBase_14108DD40, Binder_14108DD40
{
    __forceinline Callable_141093BF0(const Binder_14108DD40& t) : Binder_14108DD40(t) {}
    void Invoke() override;   // 0x0000000140BB4FA0
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;   // 0x00000001400C5CF0
    void MoveTo(void* pWhere) override;   // 0x00000001410F5400
    void CopyTo(void* pWhere) const override;   // 0x00000001410F5400
};
struct Callable_141093CB0 : CallableBase_14108DD40, Binder_14108DD40
{
    __forceinline Callable_141093CB0(const Binder_14108DD40& t) : Binder_14108DD40(t) {}
    void Invoke() override;   // 0x00000001400C5D10
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;   // 0x00000001400C5CF0
    void MoveTo(void* pWhere) override;   // 0x00000001404D5C50
    void CopyTo(void* pWhere) const override;   // 0x00000001404D5C50
};
struct Callable_141093CF0 : CallableBase_14108DD40, Binder_14108DD40
{
    __forceinline Callable_141093CF0(const Binder_14108DD40& t) : Binder_14108DD40(t) {}
    void Invoke() override;   // 0x00000001400C5D10
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;   // 0x00000001400C5CF0
    void MoveTo(void* pWhere) override;   // 0x00000001404D5C50
    void CopyTo(void* pWhere) const override;   // 0x00000001404D5C50
};
struct Callable_141094070 : CallableBase_14108DD40, Binder_14108DD40
{
    __forceinline Callable_141094070(const Binder_14108DD40& t) : Binder_14108DD40(t) {}
    void Invoke() override;   // 0x00000001400C5D10
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;   // 0x00000001400C5CF0
    void MoveTo(void* pWhere) override;   // 0x00000001404D5C50
    void CopyTo(void* pWhere) const override;   // 0x00000001404D5C50
};
template <typename C>
struct Handler_14108DD40 : Payload_14108DD40
{
    __forceinline Handler_14108DD40(const Binder_14108DD40& tFunction) { new (this) C(tFunction); }
};

struct Session_14108DD40
{
    void* p00;                      // 0x00
    void* pServices;                // 0x08
    char aUnknown10[0x390];
    Vector_14106FF30 tRemovers;     // 0x3A0

    void Subscribe();
};

// Subscribes the four event handlers and keeps the function objects that remove them again.
// 0x000000014108DD40
void Session_14108DD40::Subscribe()
{
    void* pFirst = sub_0000000140B95090((const HashMap_140B95090*)pServices);
    void* pSecond = sub_0000000140B95100((const HashMap_140B95100*)pServices);
    {
        Handler_14108DD40<Callable_141093BF0> tCallback(Binder_14108DD40((void (*)())&sub_0000000141093BF0, this));
        Payload_14108DD40 tRemove;
        tRemovers.PushBack(Element_14106FEC0(((Owner_141067400*)pFirst)->sub_0000000141067400((FunctionStorage*)&tRemove, *(Slot_14007FF80*)&tCallback)));
    }
    {
        Handler_14108DD40<Callable_141093CB0> tCallback(Binder_14108DD40((void (*)())&sub_0000000141093CB0, this));
        Payload_14108DD40 tRemove;
        tRemovers.PushBack(Element_14106FEC0(((Owner_141067510*)pFirst)->sub_0000000141067510((FunctionStorage*)&tRemove, *(Slot_14007FF80*)&tCallback)));
    }
    {
        Handler_14108DD40<Callable_141093CF0> tCallback(Binder_14108DD40(&sub_0000000141093CF0, this));
        Payload_14108DD40 tRemove;
        tRemovers.PushBack(Element_14106FEC0(((Owner_14106B410*)pSecond)->sub_000000014106B410((FunctionStorage*)&tRemove, *(Slot_14007FF80*)&tCallback)));
    }
    {
        Handler_14108DD40<Callable_141094070> tCallback(Binder_14108DD40(&sub_0000000141094070, this));
        Payload_14108DD40 tRemove;
        tRemovers.PushBack(Element_14106FEC0(((Owner_14106B520*)pSecond)->sub_000000014106B520((FunctionStorage*)&tRemove, *(Slot_14007FF80*)&tCallback)));
    }
}
