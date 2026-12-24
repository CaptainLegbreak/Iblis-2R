// 0x000000014083C260  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

struct Component_14083C260_
{
    float aValues[27] = { 0.05f, 0.1f, 0.1f, 0.1f, 0.05f, 0.1f, 0.1f, 0.1f, 8.0f, 10.0f, 1.0f, 1.0f, 1.0f, 2.0f, 1.0f, 1.0f, 5.0f, 2.0f, 1.0f, 90.0f, 1.0f, 1.0f, 1.0f, 7.0f, 1.0f, 1.0f, 0.19f };   // 0x00
};

struct Vector_14053A3A0
{
    Component_14083C260_* pBegin;
    Component_14083C260_* pEnd;
    Component_14083C260_* pCapacity;

    void sub_000000014084FCA0(Component_14083C260_&& tValue);   // 0x000000014084FCA0
};

struct Registry_14083C260;
struct Delegate_14053A3A0
{
    void (*pFn)(void* pInstance, Registry_14083C260* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_14053A3A0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14053A3A0 tValues;           // 0x38
    Delegate_14053A3A0* pBegin;         // 0x50
    Delegate_14053A3A0* pEnd;           // 0x58

    Component_14083C260_* Emplace(Registry_14083C260* pRegistry, unsigned int nEntity);
    void Publish(Registry_14083C260& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_14053A3A0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_14083C260& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_14053A3A0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_14083C260_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_14083C260_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_14053A3A0* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_14083C260_ Component_14083C260;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_14083C260;
struct Descriptor_140817D30
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14083C260
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14083C260)(int nOp, const MetaAny_14083C260* pAny, void* pOther);
struct Storage_14085A6F0;
void* sub_000000014085A6F0(int nOp, Storage_14085A6F0* pStorage, void* pOther);   // 0x000000014085A6F0
struct Object_140817D30;
Object_140817D30* sub_0000000140817D30();   // 0x0000000140817D30

template <class T>
inline void Swap_14083C260(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14083C260
{
    AnyVtable_14083C260 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14083C260()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14083C260)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14083C260(Component_14083C260* pReference)
        : pfnVtable((AnyVtable_14083C260)&sub_000000014085A6F0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14083C260 : BasicAny_14083C260
{
    void (*pVtable)();              // 0x18
    const Descriptor_140817D30* pNode;      // 0x20

    __forceinline MetaAny_14083C260() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14083C260(Component_14083C260* pReference)
        : BasicAny_14083C260(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_140817D30*)sub_0000000140817D30())
    {
    }
    __forceinline MetaAny_14083C260(MetaAny_14083C260&& other) : MetaAny_14083C260()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_14083C260(pVtable, other.pVtable);
        Swap_14083C260(pNode, other.pNode);
    }
    __forceinline MetaAny_14083C260& operator=(MetaAny_14083C260&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_14083C260(other.pVtable, pVtable);
        Swap_14083C260(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14083C260()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_14083C260 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_14083C260& tReference) { tAny = MetaAny_14083C260(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_14083C260_* Pool_14053A3A0::Emplace(Registry_14083C260* pRegistry, unsigned int nEntity)
{
    tValues.sub_000000014084FCA0(Component_14083C260_{});
    sub_00000001404CAC50(this, nEntity);
    Delegate_14053A3A0* pDelegateEnd = pEnd;
    for (Delegate_14053A3A0* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_14083C260
{
    Pool_14053A3A0& Assure();   // 0x000000014053A3A0
    Component_14083C260& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x000000014083C260
Component_14083C260& sub_000000014083C260(Registry_14083C260& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_14083C260& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
