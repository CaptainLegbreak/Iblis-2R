// 0x00000001407C3230  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
struct Inner_14025D300
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0xA0];                 // 0x18

    Inner_14025D300()
    {
        nSize = 0; pData = aBuffer; nCapacity = (long long)0x800000000000009aull; aBuffer[0] = 0;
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
struct Component_1407C3230_
{
    int nId;                                // 0x00
    Inner_14025D300 sName;                  // 0x08

};

struct Vector_1407C2F60
{
    Component_1407C3230_* pBegin;
    Component_1407C3230_* pEnd;
    Component_1407C3230_* pCapacity;

    Component_1407C3230_* sub_00000001407C86B0(Component_1407C3230_* pWhere, Component_1407C3230_&& tValue);   // 0x00000001407C86B0

    Component_1407C3230_& EmplaceBack(Component_1407C3230_&& tValue)
    {
        Component_1407C3230_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Component_1407C3230_(static_cast<Component_1407C3230_&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *sub_00000001407C86B0(pWhere, static_cast<Component_1407C3230_&&>(tValue));
    }
};

struct Registry_1407C3230;
struct Delegate_1407C2F60
{
    void (*pFn)(void* pInstance, Registry_1407C3230* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1407C2F60
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1407C2F60 tValues;           // 0x38
    Delegate_1407C2F60* pBegin;         // 0x50
    Delegate_1407C2F60* pEnd;           // 0x58

    Component_1407C3230_* Emplace(Registry_1407C3230* pRegistry, unsigned int nEntity);
    void Publish(Registry_1407C3230& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1407C2F60 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_1407C3230& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1407C2F60 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_1407C3230_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_1407C3230_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_1407C2F60* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_1407C3230_ Component_1407C3230;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_1407C3230;
struct Descriptor_1407BC050
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1407C3230
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1407C3230)(int nOp, const MetaAny_1407C3230* pAny, void* pOther);
struct Storage_1407CC050;
void* sub_00000001407CC050(int nOp, Storage_1407CC050* pStorage, void* pOther);   // 0x00000001407CC050
struct Object_1407BC050;
Object_1407BC050* sub_00000001407BC050();   // 0x00000001407BC050

template <class T>
inline void Swap_1407C3230(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1407C3230
{
    AnyVtable_1407C3230 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1407C3230()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1407C3230)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1407C3230(Component_1407C3230* pReference)
        : pfnVtable((AnyVtable_1407C3230)&sub_00000001407CC050), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1407C3230 : BasicAny_1407C3230
{
    void (*pVtable)();              // 0x18
    const Descriptor_1407BC050* pNode;      // 0x20

    __forceinline MetaAny_1407C3230() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1407C3230(Component_1407C3230* pReference)
        : BasicAny_1407C3230(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_1407BC050*)sub_00000001407BC050())
    {
    }
    __forceinline MetaAny_1407C3230(MetaAny_1407C3230&& other) : MetaAny_1407C3230()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_1407C3230(pVtable, other.pVtable);
        Swap_1407C3230(pNode, other.pNode);
    }
    __forceinline MetaAny_1407C3230& operator=(MetaAny_1407C3230&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_1407C3230(other.pVtable, pVtable);
        Swap_1407C3230(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1407C3230()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_1407C3230 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_1407C3230& tReference) { tAny = MetaAny_1407C3230(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_1407C3230_* Pool_1407C2F60::Emplace(Registry_1407C3230* pRegistry, unsigned int nEntity)
{
    {
        Component_1407C3230_ tNew{};
        Vector_1407C2F60* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_1407C3230_(static_cast<Component_1407C3230_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001407C86B0(tValues.pEnd, static_cast<Component_1407C3230_&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_1407C2F60* pDelegateEnd = pEnd;
    for (Delegate_1407C2F60* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_1407C3230
{
    Pool_1407C2F60& Assure();   // 0x00000001407C2F60
    Component_1407C3230& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x00000001407C3230
Component_1407C3230& sub_00000001407C3230(Registry_1407C3230& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_1407C3230& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
