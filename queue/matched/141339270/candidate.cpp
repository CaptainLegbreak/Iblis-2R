// Gives the callable a new function object: builds it on the heap from tFunction, then trades it for the old one.
// iblis: std:c++17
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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(unsigned long long nSize) { return sub_0000000140BB4BD0()->Allocate(nSize, 16); }

struct Handler_141339270;
struct Payload_1413832F0;

template <typename F> struct Callable_141339270;
struct Payload_1413832F0
{
    unsigned long long nValue;
    char aStorage[32];

    __forceinline Payload_1413832F0() { nValue = 1; }
    __forceinline Payload_1413832F0(Payload_1413832F0&& other)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &other.nValue);
    }

    template <typename F> __forceinline Payload_1413832F0(F tFunction)
    {
        nValue = 1;
        void* pWhere;
        if (sizeof(Callable_141339270<F>) <= sizeof(*this))
            pWhere = this;
        else
            pWhere = AllocPayload_14008F8C0(sizeof(Callable_141339270<F>));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Callable_141339270<F>(static_cast<F&&>(tFunction));
    }
    __forceinline ~Payload_1413832F0() { Clear(); }
    __forceinline void Swap(Payload_1413832F0& other) 
    {
        Payload_1413832F0 tOther(static_cast<Payload_1413832F0&&>(*this));
        *this = static_cast<Payload_1413832F0&&>(other);
        other = static_cast<Payload_1413832F0&&>(tOther);
    }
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
    Payload_1413832F0& Assign(Handler_141339270&& f);
    __forceinline Payload_1413832F0& operator=(Payload_1413832F0&& other)
    {
        Clear();
        sub_000000014008F8C0(&nValue, &other.nValue);
        return *this;
    }
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects a payload holds.
struct CallableBase_141339270   // vtable 0x0000000141717548
{
    __forceinline CallableBase_141339270() {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) const = 0;
    virtual void MoveTo(void* pWhere) = 0;
    virtual void CopyTo(void* pWhere) const = 0;
};
// One function object behind that interface.
template <typename F> struct Callable_141339270 : CallableBase_141339270, F
{
    __forceinline Callable_141339270(F&& other) : F(static_cast<F&&>(other)) {}
    void Destroy(int nFlags) override;
    void Invoke() override;
    void GetInfo(PayloadInfo_14008F8C0* pInfo) const override;
    void MoveTo(void* pWhere) override;
    void CopyTo(void* pWhere) const override;
};

// The function object: an owner held weakly, a name and a number.
struct Object141338500;
void sub_0000000141338500(Object141338500* pThis);   // 0x0000000141338500
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Text_141339270
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline Text_141339270(const Text_141339270& other) { sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
};
struct Handler_141339270
{
    void* pObject;                          // 0x00
    void* pRef;                             // 0x08
    Text_141339270 tName;                   // 0x10
    unsigned long long nValue;              // 0x38

    __forceinline Handler_141339270(Handler_141339270&& other) : pObject(other.pObject), pRef(other.pRef), tName((other.pRef = nullptr, other.tName)), nValue(other.nValue) {}
    __forceinline ~Handler_141339270() { sub_0000000141338500((Object141338500*)this); }
};
template <> void Callable_141339270<Handler_141339270>::Destroy(int nFlags);   // 0x00000001413398C0
template <> void Callable_141339270<Handler_141339270>::Invoke();   // 0x0000000141339810
template <> void Callable_141339270<Handler_141339270>::GetInfo(PayloadInfo_14008F8C0* pInfo) const;   // 0x000000014016FC70
template <> void Callable_141339270<Handler_141339270>::MoveTo(void* pWhere);   // 0x0000000141339790
template <> void Callable_141339270<Handler_141339270>::CopyTo(void* pWhere) const;   // 0x00000001413397A0

// 0x0000000141339270
Payload_1413832F0& Payload_1413832F0::Assign(Handler_141339270&& f)
{
    Payload_1413832F0(static_cast<Handler_141339270&&>(f)).Swap(*this);
    return *this;
}
