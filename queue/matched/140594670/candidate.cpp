// 0x0000000140594670  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
        pData = aBuffer; nSize = 0; nCapacity = (long long)0x800000000000009aull; aBuffer[0] = 0;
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
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Table_140594670
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_140594670() : nBucketCount(8), fMaxLoad(1.0f) { nCount = 0; ppBuckets = nullptr; }
    ~Table_140594670() { Member_14006EFD0((D2BucketTable*)this); }
};
struct Component_140594670_
{
    Inner_14025D300 sName;                  // 0x00
    Table_140594670 tTable;                         // 0xB8

};

struct Object_14050EF40;
Object_14050EF40* sub_000000014050EF40(Object_14050EF40* pThis, Object_14050EF40* pOther);   // 0x000000014050EF40

struct Vector_140534FA0
{
    Component_140594670_* pBegin;
    Component_140594670_* pEnd;
    Component_140594670_* pCapacity;

    Component_140594670_* sub_0000000140561740(Component_140594670_* pWhere, Component_140594670_&& tValue);   // 0x0000000140561740

    Component_140594670_& EmplaceBack(Component_140594670_&& tValue)
    {
        Component_140594670_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            sub_000000014050EF40((Object_14050EF40*)pWhere, (Object_14050EF40*)&tValue);
            ++pEnd;
            return *pWhere;
        }
        return *sub_0000000140561740(pWhere, static_cast<Component_140594670_&&>(tValue));
    }
};

struct Registry_140594670;
struct Delegate_140534FA0
{
    void (*pFn)(void* pInstance, Registry_140594670* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_140534FA0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140534FA0 tValues;           // 0x38
    Delegate_140534FA0* pBegin;         // 0x50
    Delegate_140534FA0* pEnd;           // 0x58

    Component_140594670_* Emplace(Registry_140594670* pRegistry, unsigned int nEntity);
    void Publish(Registry_140594670& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140534FA0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140594670& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140534FA0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140594670_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140594670_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_140534FA0* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140594670_ Component_140594670;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140594670;
struct Descriptor_14050ACC0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140594670
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140594670)(int nOp, const MetaAny_140594670* pAny, void* pOther);
struct Storage_140596100;
void* sub_0000000140596100(int nOp, Storage_140596100* pStorage, void* pOther);   // 0x0000000140596100
struct Object_14050ACC0;
Object_14050ACC0* sub_000000014050ACC0();   // 0x000000014050ACC0

template <class T>
inline void Swap_140594670(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140594670
{
    AnyVtable_140594670 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140594670()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140594670)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140594670(Component_140594670* pReference)
        : pfnVtable((AnyVtable_140594670)&sub_0000000140596100), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140594670 : BasicAny_140594670
{
    void (*pVtable)();              // 0x18
    const Descriptor_14050ACC0* pNode;      // 0x20

    __forceinline MetaAny_140594670() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140594670(Component_140594670* pReference)
        : BasicAny_140594670(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_14050ACC0*)sub_000000014050ACC0())
    {
    }
    __forceinline MetaAny_140594670(MetaAny_140594670&& other) : MetaAny_140594670()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_140594670(pVtable, other.pVtable);
        Swap_140594670(pNode, other.pNode);
    }
    __forceinline MetaAny_140594670& operator=(MetaAny_140594670&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_140594670(other.pVtable, pVtable);
        Swap_140594670(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140594670()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_140594670 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_140594670& tReference) { tAny = MetaAny_140594670(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140594670_* Pool_140534FA0::Emplace(Registry_140594670* pRegistry, unsigned int nEntity)
{
    {
        Component_140594670_ tNew{};
        Vector_140534FA0* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            sub_000000014050EF40((Object_14050EF40*)tValues.pEnd, (Object_14050EF40*)&tNew);
            ++v->pEnd;
        }
        else
            v->sub_0000000140561740(tValues.pEnd, static_cast<Component_140594670_&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_140534FA0* pDelegateEnd = pEnd;
    for (Delegate_140534FA0* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140594670
{
    Pool_140534FA0& Assure();   // 0x0000000140534FA0
    Component_140594670& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140594670
Component_140594670& sub_0000000140594670(Registry_140594670& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_140594670& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
