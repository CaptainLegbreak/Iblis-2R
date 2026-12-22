// 0x0000000140603540  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with its buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1402A5050
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0xA0];                 // 0x18

    Inner_1402A5050()
    {
        pData = aBuffer; nSize = 0; nCapacity = (long long)0x800000000000009aull; aBuffer[0] = 0;
    }
    Inner_1402A5050(Inner_1402A5050&& tOther);   // 0x00000001402A5050
    ~Inner_1402A5050()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Table_140603540
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_140603540() : nBucketCount(8), fMaxLoad(1.0f) { nCount = 0; ppBuckets = nullptr; }
    ~Table_140603540() { Member_140079D20((D2BucketTable*)this); }
};
struct Component_140603540_
{
    Inner_1402A5050 sName;                  // 0x00
    Table_140603540 tTable;                         // 0xB8

};

struct Object_14057D950;
Object_14057D950* sub_000000014057D950(Object_14057D950* pThis, Object_14057D950* pOther);   // 0x000000014057D950

struct Vector_1405A38D0
{
    Component_140603540_* pBegin;
    Component_140603540_* pEnd;
    Component_140603540_* pCapacity;

    Component_140603540_* sub_00000001405D02F0(Component_140603540_* pWhere, Component_140603540_&& tValue);   // 0x00000001405D02F0

    Component_140603540_& EmplaceBack(Component_140603540_&& tValue)
    {
        Component_140603540_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            sub_000000014057D950((Object_14057D950*)pWhere, (Object_14057D950*)&tValue);
            ++pEnd;
            return *pWhere;
        }
        return *sub_00000001405D02F0(pWhere, static_cast<Component_140603540_&&>(tValue));
    }
};

struct Registry_140603540;
struct Delegate_1405A38D0
{
    void (*pFn)(void* pInstance, Registry_140603540* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1405A38D0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1405A38D0 tValues;           // 0x38
    Delegate_1405A38D0* pBegin;         // 0x50
    Delegate_1405A38D0* pEnd;           // 0x58

    Component_140603540_* Emplace(Registry_140603540* pRegistry, unsigned int nEntity);
    void Publish(Registry_140603540& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1405A38D0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140603540& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1405A38D0 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140603540_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140603540_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_1405A38D0* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140603540_ Component_140603540;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140603540;
struct Descriptor_1405796D0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140603540
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140603540)(int nOp, const MetaAny_140603540* pAny, void* pOther);
struct Storage_140604FD0;
void* sub_0000000140604FD0(int nOp, Storage_140604FD0* pStorage, void* pOther);   // 0x0000000140604FD0
struct Object_1405796D0;
Object_1405796D0* sub_00000001405796D0();   // 0x00000001405796D0

template <class T>
inline void Swap_140603540(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140603540
{
    AnyVtable_140603540 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140603540()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140603540)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140603540(Component_140603540* pReference)
        : pfnVtable((AnyVtable_140603540)&sub_0000000140604FD0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140603540 : BasicAny_140603540
{
    void (*pVtable)();              // 0x18
    const Descriptor_1405796D0* pNode;      // 0x20

    __forceinline MetaAny_140603540() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140603540(Component_140603540* pReference)
        : BasicAny_140603540(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_1405796D0*)sub_00000001405796D0())
    {
    }
    __forceinline MetaAny_140603540(MetaAny_140603540&& other) : MetaAny_140603540()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140603540(pVtable, other.pVtable);
        Swap_140603540(pNode, other.pNode);
    }
    __forceinline MetaAny_140603540& operator=(MetaAny_140603540&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_140603540(other.pVtable, pVtable);
        Swap_140603540(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140603540()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_140603540 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_140603540& tReference) { tAny = MetaAny_140603540(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140603540_* Pool_1405A38D0::Emplace(Registry_140603540* pRegistry, unsigned int nEntity)
{
    {
        Component_140603540_ tNew{};
        Vector_1405A38D0* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            sub_000000014057D950((Object_14057D950*)tValues.pEnd, (Object_14057D950*)&tNew);
            ++v->pEnd;
        }
        else
            v->sub_00000001405D02F0(tValues.pEnd, static_cast<Component_140603540_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_1405A38D0* pDelegateEnd = pEnd;
    for (Delegate_1405A38D0* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140603540
{
    Pool_1405A38D0& Assure();   // 0x00000001405A38D0
    Component_140603540& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140603540
Component_140603540& sub_0000000140603540(Registry_140603540& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140603540& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
