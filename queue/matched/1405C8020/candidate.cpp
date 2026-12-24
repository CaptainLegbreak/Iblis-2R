// 0x00000001405C8020  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

struct Array_1405C9AC0;
void sub_00000001405C9AC0(Array_1405C9AC0* pDst, Array_1405C9AC0* pSrc);   // 0x00000001405C9AC0
struct Array_1405C8020
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char aStorage[0x520];                   // 0x18

    Array_1405C8020() { nCount = 0; pData = aStorage; nCapacity = 0x8000000000000008ull; }
    Array_1405C8020(Array_1405C8020&& tOther)
    {
        pData = aStorage;
        nCount = 0;
        nCapacity = 0x8000000000000008ull;
        sub_00000001405C9AC0((Array_1405C9AC0*)this, (Array_1405C9AC0*)&tOther);
    }
    ~Array_1405C8020()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Component_1405C8020_
{
    bool bField00 = false;                  // 0x00
    float fField04 = 0.5f;                  // 0x04
    float fField08 = 50.0f;                 // 0x08
    int nField0C = 8;                       // 0x0C
    int nField10 = 3;                       // 0x10
    Array_1405C8020 tArray;                         // 0x18
};

struct Vector_1405CBCC0
{
    Component_1405C8020_* pBegin;
    Component_1405C8020_* pEnd;
    Component_1405C8020_* pCapacity;

    Component_1405C8020_* sub_00000001405CD8F0(Component_1405C8020_* pWhere, Component_1405C8020_&& tValue);   // 0x00000001405CD8F0
};

struct Registry_1405C8020;
struct Delegate_1405CBCC0
{
    void (*pFn)(void* pInstance, Registry_1405C8020* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1405CBCC0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1405CBCC0 tValues;           // 0x38
    Delegate_1405CBCC0* pBegin;         // 0x50
    Delegate_1405CBCC0* pEnd;           // 0x58

    Component_1405C8020_* Emplace(Registry_1405C8020* pRegistry, unsigned int nEntity);
    void Publish(Registry_1405C8020& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1405CBCC0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_1405C8020& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1405CBCC0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_1405C8020_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_1405C8020_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_1405CBCC0* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_1405C8020_ Component_1405C8020;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_1405C8020;
struct Descriptor_1405BA530
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1405C8020
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1405C8020)(int nOp, const MetaAny_1405C8020* pAny, void* pOther);
struct Storage_1405D1880;
void* sub_00000001405D1880(int nOp, Storage_1405D1880* pStorage, void* pOther);   // 0x00000001405D1880
struct Object_1405BA530;
Object_1405BA530* sub_00000001405BA530();   // 0x00000001405BA530

template <class T>
inline void Swap_1405C8020(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1405C8020
{
    AnyVtable_1405C8020 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1405C8020()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1405C8020)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1405C8020(Component_1405C8020* pReference)
        : pfnVtable((AnyVtable_1405C8020)&sub_00000001405D1880), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1405C8020 : BasicAny_1405C8020
{
    void (*pVtable)();              // 0x18
    const Descriptor_1405BA530* pNode;      // 0x20

    __forceinline MetaAny_1405C8020() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1405C8020(Component_1405C8020* pReference)
        : BasicAny_1405C8020(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_1405BA530*)sub_00000001405BA530())
    {
    }
    __forceinline MetaAny_1405C8020(MetaAny_1405C8020&& other) : MetaAny_1405C8020()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_1405C8020(pVtable, other.pVtable);
        Swap_1405C8020(pNode, other.pNode);
    }
    __forceinline MetaAny_1405C8020& operator=(MetaAny_1405C8020&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_1405C8020(other.pVtable, pVtable);
        Swap_1405C8020(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1405C8020()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_1405C8020 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_1405C8020& tReference) { tAny = MetaAny_1405C8020(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_1405C8020_* Pool_1405CBCC0::Emplace(Registry_1405C8020* pRegistry, unsigned int nEntity)
{
    {
        Component_1405C8020_&& tNew = Component_1405C8020_{};
        Vector_1405CBCC0* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_1405C8020_(static_cast<Component_1405C8020_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001405CD8F0(tValues.pEnd, static_cast<Component_1405C8020_&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_1405CBCC0* pDelegateEnd = pEnd;
    for (Delegate_1405CBCC0* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_1405C8020
{
    Pool_1405CBCC0& Assure();   // 0x00000001405CBCC0
    Component_1405C8020& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x00000001405C8020
Component_1405C8020& sub_00000001405C8020(Registry_1405C8020& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_1405C8020& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
