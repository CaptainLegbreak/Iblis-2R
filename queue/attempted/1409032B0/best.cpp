// iblis: std:c++17
#include <new>
#include <xmmintrin.h>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

// The reference counts of a shared object.
class __declspec(novtable) RefCount
{
public:
    RefCount() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef
{
    T* pObject;            // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount* c) : pObject(p), pRefCount(c) {}
    SharedRef(const SharedRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef()
    {
        RefCount* const pCount = pRefCount;
        if (pCount != nullptr)
        {
            if (pObject) { _ReadWriteBarrier(); }   // non-original, no code: one more use of the reference picks its register
            pCount->Release();
        }
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef t(static_cast<SharedRef&&>(o));
        Swap(t);
        return *this;
    }
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const void* const g_0000000141672290[];   // 0x0000000141672290
// Two matrices.
struct alignas(16) Transform
{
    float a[32];
    const Transform& Get() const { return *this; }
};
// A function object that returns a fixed value.
struct FixedValue
{
    explicit FixedValue(const Transform& t) : tValue(t) { std::launder(this)->pVtbl = g_0000000141672290; }
    const void* pVtbl;   // 0x00
    Transform tValue;    // 0x10
};
// A callback: bit 0 set means a heap pointer (1 alone is empty), clear means the function object lives in the slot.
struct Callback
{
    unsigned long long nValue;
    char aStorage[32];

    struct Fixed { Transform t; };   // the closure's one capture
    explicit Callback(const Transform& tValue)
    {
        const Transform t = tValue.Get();
        Set([t]() { return t; });
    }
    template <class F> __forceinline void Set(F tFunction)
    {
        nValue = 1;
        const Fixed& tFixed = *(const Fixed*)&tFunction;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pWhere = pfnAllocate(pAllocator, sizeof(FixedValue), alignof(FixedValue));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) FixedValue(tFixed.t);
    }
    ~Callback() { Clear(); }
    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
    void Clear()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Callback& operator=(Callback&& tOther)
    {
        Clear();
        sub_000000014007FF80(&nValue, &tOther.nValue);
        return *this;
    }
};

struct Shared_1407D2660;
struct OwnerArray_1407D2EB0
{
    Shared_1407D2660** pData;         // 0x00
    unsigned long long nCount;        // 0x08

    Shared_1407D2660* const* begin() const { return pData; }
    Shared_1407D2660* const* end() const { return pData + nCount; }
};
void sub_00000001407D2660(OwnerArray_1407D2EB0* pArray, Shared_1407D2660* const& pValue);   // 0x00000001407D2660
struct Table_1409066F0;
struct List_1409066F0;
List_1409066F0* sub_00000001409066F0(Table_1409066F0* pThis, const int* pKey);   // 0x00000001409066F0

// A property's value: its size and what gives it.
struct PropertyValue
{
    int nSize;             // 0x00
    Callback tCallback;    // 0x08
};
struct Property
{
    int nId;               // 0x00
    PropertyValue tValue;  // 0x08
};
template <int nId> struct PropertyId {};
struct PropertyTable
{
    Property& At(const int& nId);   // 0x0000000140906DD0
    template <int nId> void Set(PropertyId<nId>, int nSize, Callback&& tCallback)
    {
        const int nKey = nId;
        Property& tProperty = At(nKey);
        tProperty.nId = nId;
        tProperty.tValue.nSize = nSize;
        tProperty.tValue.tCallback = static_cast<Callback&&>(tCallback);
    }

    char aData[0x40];
};
// Puts each value it is given at the end of an array.
struct BackInserter
{
    OwnerArray_1407D2EB0* pList;
    void Put(Shared_1407D2660* const& p) { sub_00000001407D2660(pList, p); }
};
template <class I, class O> inline void Copy(I pFirst, I pLast, O tTo)
{
    for (; pFirst != pLast; ++pFirst)
        tTo.Put(*pFirst);
}
struct Look
{
    float aValues[4];
    int nFlags;
};
struct Owner_1408F6BD0;
struct Child;
struct Element;
Element* sub_00000001408F6BD0(Owner_1408F6BD0* pOwner, void* pPosition, SharedRef<Child> tChild);   // 0x00000001408F6BD0
// iblis: differs the body it returns is the element, here with all its members; the handle is the shared reference
Element* sub_00000001408F6B30(Element* pOwner, void* pValue);   // 0x00000001408F6B30
// iblis: differs its owner is the element, here with all its members
// One element; every step hands the element back, so that the steps can be chained.
struct Element
{
    char _pad00[0x18];
    unsigned int nFlags;           // 0x18
    char _pad1C[4];
    PropertyTable tProperties;     // 0x20
    char aClassTable[0xFC - 0x60];  // 0x60
    Look tLook;                    // 0xFC

    Element& AddStyle(void* pName) { return *sub_00000001408F6B30(this, pName); }
    Element& AddClasses(const OwnerArray_1407D2EB0& tClasses)
    {
        AddToList(10, tClasses.begin(), tClasses.end());
        return *this;
    }
    void AddToList(int nKind, Shared_1407D2660* const* pFirst, Shared_1407D2660* const* pLast)
    {
        OwnerArray_1407D2EB0* const pList = (OwnerArray_1407D2EB0*)sub_00000001409066F0((Table_1409066F0*)aClassTable, &nKind);
        Copy(pFirst, pLast, BackInserter{ pList });
    }
    Element& SetLook(const Look& t)
    {
        tLook = t;
        return *this;
    }
    template <int nId> Element& SetProperty(PropertyId<nId> tId, int nSize, Callback&& tCallback)
    {
        tProperties.Set(tId, nSize, static_cast<Callback&&>(tCallback));
        return *this;
    }
    Element& AddFlags(unsigned int n)
    {
        nFlags |= n;
        return *this;
    }
};
struct Owner_1408F6BD0
{
    Element& Add(void* pPosition, const SharedRef<Child>& tChild) { return *sub_00000001408F6BD0(this, pPosition, tChild); }
};
// The function object that adds one element: what it needs by reference.
struct AddElement_1409032B0   // a closure
{
    Owner_1408F6BD0* pOwner;            // 0x00
    void* const* pStyle;                // 0x08
    const OwnerArray_1407D2EB0* pClasses;    // 0x10
    const Look* pLook;                  // 0x18
    const Transform* pValue;               // 0x20

    Element* operator()(void* pPosition, SharedRef<Child> tChild) const;
};

// Adds an element for the child, with its style classes and its look.
// 0x00000001409032B0
Element* AddElement_1409032B0::operator()(void* pPosition, SharedRef<Child> tChild) const
{
    return &pOwner->Add(pPosition, tChild)
        .AddStyle(*pStyle)
        .AddClasses(*pClasses)
        .SetLook(*pLook)
        .SetProperty(PropertyId<0x15>(), sizeof(Transform), Callback(pValue->Get()));
}
