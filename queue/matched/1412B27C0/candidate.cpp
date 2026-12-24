// Gives the callable a new function object: builds it on the heap from tFunction, then trades it for the old one.
// iblis: std:c++17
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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(unsigned long long nSize) { return sub_0000000140B3AC60()->Allocate(nSize, 16); }

struct Handler_1412B27C0;
struct Payload_1412F4B00;

template <typename F> struct Callable_1412B27C0;
struct Payload_1412F4B00
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1412F4B00() { nValue = 1; }
    __forceinline Payload_1412F4B00(Payload_1412F4B00&& other)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &other.nValue);
    }

    template <typename F> __forceinline Payload_1412F4B00(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_1412B27C0<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14007FF80(sizeof(Callable_1412B27C0<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Callable_1412B27C0<F>(static_cast<F&&>(tFunction));
    }
    __forceinline ~Payload_1412F4B00() { Clear(); }
    __forceinline void Swap(Payload_1412F4B00& other) 
    {
        Payload_1412F4B00 tOther(static_cast<Payload_1412F4B00&&>(*this));
        *this = static_cast<Payload_1412F4B00&&>(other);
        other = static_cast<Payload_1412F4B00&&>(tOther);
    }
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
    Payload_1412F4B00& Assign(Handler_1412B27C0&& f);
    __forceinline Payload_1412F4B00& operator=(Payload_1412F4B00&& other)
    {
        Clear();
        sub_000000014007FF80(&nValue, &other.nValue);
        return *this;
    }
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct CallableBase_1412B27C0   // vtable 0x000000014162B7F8
{
    __forceinline CallableBase_1412B27C0() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_1412B27C0 : CallableBase_1412B27C0, F
{
    __forceinline Callable_1412B27C0(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14007FF80* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

// The function object: an owner held weakly, a name and a number.
struct Object1412B1A50;
void sub_00000001412B1A50(Object1412B1A50* pThis);   // 0x00000001412B1A50
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Text_1412B27C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline Text_1412B27C0(const Text_1412B27C0& other) { sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
};
struct Handler_1412B27C0
{
    void* pObject;                          // 0x00
    void* pRef;                             // 0x08
    Text_1412B27C0 tName;                   // 0x10
    unsigned long long nValue;              // 0x38

    __forceinline Handler_1412B27C0(Handler_1412B27C0&& other) : pObject(other.pObject), pRef(other.pRef), tName((other.pRef = nullptr, other.tName)), nValue(other.nValue) {}
    __forceinline ~Handler_1412B27C0() { sub_00000001412B1A50((Object1412B1A50*)this); }
};
template <> void Callable_1412B27C0<Handler_1412B27C0>::Destroy(int nFlags);   // 0x00000001412B2E10
template <> void Callable_1412B27C0<Handler_1412B27C0>::Invoke();   // 0x00000001412B2D60
template <> void Callable_1412B27C0<Handler_1412B27C0>::GetInfo(PayloadInfo_14007FF80* pInfo) const;   // 0x0000000140141730
template <> void Callable_1412B27C0<Handler_1412B27C0>::MoveTo(void* pWhere);   // 0x00000001412B2CE0
template <> void Callable_1412B27C0<Handler_1412B27C0>::CopyTo(void* pWhere) const;   // 0x00000001412B2CF0

// 0x00000001412B27C0
Payload_1412F4B00& Payload_1412F4B00::Assign(Handler_1412B27C0&& f)
{
    Payload_1412F4B00(static_cast<Handler_1412B27C0&&>(f)).Swap(*this);
    return *this;
}
