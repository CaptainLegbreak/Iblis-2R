// 0x0000000140512FB0  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

// A string with its buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80()
    {
        nSize = 0; aBuffer[0] = 0; pData = aBuffer; nCapacity = (long long)0x800000000000003full;
    }
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Vector3_140512FB0
{
    float x, y, z;
};
extern const Vector3_140512FB0 g_0000000141575350;   // 0x0000000141575350
struct Component_140512FB0_
{
    Inner_1404B0A80 sName;                  // 0x00
    int nId = -1;                           // 0x58
    Vector3_140512FB0 tOffset = g_0000000141575350; // 0x5C
    bool bEnabled = true;                   // 0x68

};

struct Vector_140520740
{
    Component_140512FB0_* pBegin;
    Component_140512FB0_* pEnd;
    Component_140512FB0_* pCapacity;

    Component_140512FB0_* sub_0000000140551D80(Component_140512FB0_* pWhere, Component_140512FB0_&& tValue);   // 0x0000000140551D80

    Component_140512FB0_& EmplaceBack(Component_140512FB0_&& tValue)
    {
        Component_140512FB0_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Component_140512FB0_(static_cast<Component_140512FB0_&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *sub_0000000140551D80(pWhere, static_cast<Component_140512FB0_&&>(tValue));
    }
};

struct Registry_140512FB0;
struct Delegate_140520740
{
    void (*pFn)(void* pInstance, Registry_140512FB0* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_140520740
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140520740 tValues;           // 0x38
    Delegate_140520740* pBegin;         // 0x50
    Delegate_140520740* pEnd;           // 0x58

    Component_140512FB0_* Emplace(Registry_140512FB0* pRegistry, unsigned int nEntity);
    void Publish(Registry_140512FB0& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140520740 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140512FB0& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140520740 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140512FB0_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140512FB0_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_140520740* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140512FB0_ Component_140512FB0;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140512FB0;
struct Descriptor_14050AFF0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140512FB0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140512FB0)(int nOp, const MetaAny_140512FB0* pAny, void* pOther);
struct Storage_140563590;
void* sub_0000000140563590(int nOp, Storage_140563590* pStorage, void* pOther);   // 0x0000000140563590
struct Object_14050AFF0;
Object_14050AFF0* sub_000000014050AFF0();   // 0x000000014050AFF0

template <class T>
inline void Swap_140512FB0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140512FB0
{
    AnyVtable_140512FB0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140512FB0()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140512FB0)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140512FB0(Component_140512FB0* pReference)
        : pfnVtable((AnyVtable_140512FB0)&sub_0000000140563590), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140512FB0 : BasicAny_140512FB0
{
    void (*pVtable)();              // 0x18
    const Descriptor_14050AFF0* pNode;      // 0x20

    __forceinline MetaAny_140512FB0() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140512FB0(Component_140512FB0* pReference)
        : BasicAny_140512FB0(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_14050AFF0*)sub_000000014050AFF0())
    {
    }
    __forceinline MetaAny_140512FB0(MetaAny_140512FB0&& other) : MetaAny_140512FB0()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_140512FB0(pVtable, other.pVtable);
        Swap_140512FB0(pNode, other.pNode);
    }
    __forceinline MetaAny_140512FB0& operator=(MetaAny_140512FB0&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_140512FB0(other.pVtable, pVtable);
        Swap_140512FB0(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140512FB0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_140512FB0 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_140512FB0& tReference) { tAny = MetaAny_140512FB0(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140512FB0_* Pool_140520740::Emplace(Registry_140512FB0* pRegistry, unsigned int nEntity)
{
    {
        Component_140512FB0_ tNew{};
        Vector_140520740* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_140512FB0_(static_cast<Component_140512FB0_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_0000000140551D80(tValues.pEnd, static_cast<Component_140512FB0_&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_140520740* pDelegateEnd = pEnd;
    for (Delegate_140520740* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140512FB0
{
    Pool_140520740& Assure();   // 0x0000000140520740
    Component_140512FB0& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140512FB0
Component_140512FB0& sub_0000000140512FB0(Registry_140512FB0& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_140512FB0& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
