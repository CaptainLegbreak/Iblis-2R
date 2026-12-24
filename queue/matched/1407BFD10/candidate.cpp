// 0x00000001407BFD10  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
// A string with its buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14025D300
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0xA0];                 // 0x18

    Inner_14025D300()
    {
        nSize = 0;
        aBuffer[0] = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000009aull;
    }
    Inner_14025D300(Inner_14025D300&& tOther);   // 0x000000014025D300
    ~Inner_14025D300()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
class RefCount_1407BFD10
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* Slot0() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct SharedRef_1407BFD10
{
    void* pObject;                          // 0x00
    RefCount_1407BFD10* pRefCount;                  // 0x08

    SharedRef_1407BFD10() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1407BFD10(SharedRef_1407BFD10&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount) { tOther.pObject = nullptr; tOther.pRefCount = nullptr; }
    ~SharedRef_1407BFD10()
    {
        RefCount_1407BFD10* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
struct Component_1407BFD10_
{
    Inner_14025D300 sName;                  // 0x00
    SharedRef_1407BFD10 tRef;                       // 0xB8
};

struct Vector_1404CDEB0
{
    Component_1407BFD10_* pBegin;
    Component_1407BFD10_* pEnd;
    Component_1407BFD10_* pCapacity;

    Component_1407BFD10_* sub_00000001407C8470(Component_1407BFD10_* pWhere, Component_1407BFD10_&& tValue);   // 0x00000001407C8470
};

struct Registry_1407BFD10;
struct Delegate_1404CDEB0
{
    void (*pFn)(void* pInstance, Registry_1407BFD10* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1404CDEB0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1404CDEB0 tValues;           // 0x38
    Delegate_1404CDEB0* pBegin;         // 0x50
    Delegate_1404CDEB0* pEnd;           // 0x58

    Component_1407BFD10_* Emplace(Registry_1407BFD10* pRegistry, unsigned int nEntity);
    void Publish(Registry_1407BFD10& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1404CDEB0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_1407BFD10& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1404CDEB0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_1407BFD10_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_1407BFD10_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_1404CDEB0* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_1407BFD10_ Component_1407BFD10;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_1407BFD10;
struct Descriptor_1407BBC10
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1407BFD10
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1407BFD10)(int nOp, const MetaAny_1407BFD10* pAny, void* pOther);
struct Storage_1407CB3C0;
void* sub_00000001407CB3C0(int nOp, Storage_1407CB3C0* pStorage, void* pOther);   // 0x00000001407CB3C0
struct Descriptor_1407BBC10;
Descriptor_1407BBC10* sub_00000001407BBC10();   // 0x00000001407BBC10

template <class T>
inline void Swap_1407BFD10(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1407BFD10
{
    AnyVtable_1407BFD10 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1407BFD10()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1407BFD10)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1407BFD10(Component_1407BFD10* pReference)
        : pfnVtable((AnyVtable_1407BFD10)&sub_00000001407CB3C0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1407BFD10 : BasicAny_1407BFD10
{
    void (*pVtable)();              // 0x18
    const Descriptor_1407BBC10* pNode;      // 0x20

    __forceinline MetaAny_1407BFD10() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1407BFD10(Component_1407BFD10* pReference)
        : BasicAny_1407BFD10(pReference), pVtable(&sub_0000000140063C80), pNode(sub_00000001407BBC10())
    {
    }
    __forceinline MetaAny_1407BFD10(MetaAny_1407BFD10&& other) : MetaAny_1407BFD10()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_1407BFD10(pVtable, other.pVtable);
        Swap_1407BFD10(pNode, other.pNode);
    }
    __forceinline MetaAny_1407BFD10& operator=(MetaAny_1407BFD10&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_1407BFD10(other.pVtable, pVtable);
        Swap_1407BFD10(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1407BFD10()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_1407BFD10 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_1407BFD10& tReference) { tAny = MetaAny_1407BFD10(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_1407BFD10_* Pool_1404CDEB0::Emplace(Registry_1407BFD10* pRegistry, unsigned int nEntity)
{
    {
        Component_1407BFD10_&& tNew = Component_1407BFD10_{};
        Vector_1404CDEB0* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_1407BFD10_(static_cast<Component_1407BFD10_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001407C8470(tValues.pEnd, static_cast<Component_1407BFD10_&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_1404CDEB0* pDelegateEnd = pEnd;
    for (Delegate_1404CDEB0* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_1407BFD10
{
    Pool_1404CDEB0& Assure();   // 0x00000001404CDEB0
    Component_1407BFD10& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x00000001407BFD10
Component_1407BFD10& sub_00000001407BFD10(Registry_1407BFD10& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_1407BFD10& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
