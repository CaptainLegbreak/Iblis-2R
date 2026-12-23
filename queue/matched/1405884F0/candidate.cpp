// 0x00000001405884F0  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0()
    {
        nSize = 0; aBuffer[0] = 0; pData = aBuffer; nCapacity = (long long)0x800000000000003full;
    }
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Vector3_1405819C0
{
    float x, y, z;
};
extern const Vector3_1405819C0 g_00000001416530F0;   // 0x00000001416530F0
struct Component_1405884F0_
{
    Inner_14051EDB0 sName;                  // 0x00
    int nId = -1;                           // 0x58
    Vector3_1405819C0 tOffset = g_00000001416530F0; // 0x5C

};

struct Vector_1405A4C70
{
    Component_1405884F0_* pBegin;
    Component_1405884F0_* pEnd;
    Component_1405884F0_* pCapacity;

    Component_1405884F0_* sub_00000001405C0370(Component_1405884F0_* pWhere, Component_1405884F0_&& tValue);   // 0x00000001405C0370

    Component_1405884F0_& EmplaceBack(Component_1405884F0_&& tValue)
    {
        Component_1405884F0_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Component_1405884F0_(static_cast<Component_1405884F0_&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *sub_00000001405C0370(pWhere, static_cast<Component_1405884F0_&&>(tValue));
    }
};

struct Registry_1405884F0;
struct Delegate_1405A4C70
{
    void (*pFn)(void* pInstance, Registry_1405884F0* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1405A4C70
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1405A4C70 tValues;           // 0x38
    Delegate_1405A4C70* pBegin;         // 0x50
    Delegate_1405A4C70* pEnd;           // 0x58

    Component_1405884F0_* Emplace(Registry_1405884F0* pRegistry, unsigned int nEntity);
    void Publish(Registry_1405884F0& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1405A4C70 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_1405884F0& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1405A4C70 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_1405884F0_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_1405884F0_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_1405A4C70* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_1405884F0_ Component_1405884F0;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1405884F0;
struct Descriptor_140578D40
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1405884F0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1405884F0)(int nOp, const MetaAny_1405884F0* pAny, void* pOther);
struct Storage_1405D2AF0;
void* sub_00000001405D2AF0(int nOp, Storage_1405D2AF0* pStorage, void* pOther);   // 0x00000001405D2AF0
struct Object_140578D40;
Object_140578D40* sub_0000000140578D40();   // 0x0000000140578D40

template <class T>
inline void Swap_1405884F0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1405884F0
{
    AnyVtable_1405884F0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1405884F0()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1405884F0)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1405884F0(Component_1405884F0* pReference)
        : pfnVtable((AnyVtable_1405884F0)&sub_00000001405D2AF0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1405884F0 : BasicAny_1405884F0
{
    void (*pVtable)();              // 0x18
    const Descriptor_140578D40* pNode;      // 0x20

    __forceinline MetaAny_1405884F0() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1405884F0(Component_1405884F0* pReference)
        : BasicAny_1405884F0(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_140578D40*)sub_0000000140578D40())
    {
    }
    __forceinline MetaAny_1405884F0(MetaAny_1405884F0&& other) : MetaAny_1405884F0()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_1405884F0(pVtable, other.pVtable);
        Swap_1405884F0(pNode, other.pNode);
    }
    __forceinline MetaAny_1405884F0& operator=(MetaAny_1405884F0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_1405884F0(other.pVtable, pVtable);
        Swap_1405884F0(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1405884F0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_1405884F0 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_1405884F0& tReference) { tAny = MetaAny_1405884F0(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_1405884F0_* Pool_1405A4C70::Emplace(Registry_1405884F0* pRegistry, unsigned int nEntity)
{
    {
        Component_1405884F0_ tNew{};
        Vector_1405A4C70* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_1405884F0_(static_cast<Component_1405884F0_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001405C0370(tValues.pEnd, static_cast<Component_1405884F0_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_1405A4C70* pDelegateEnd = pEnd;
    for (Delegate_1405A4C70* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_1405884F0
{
    Pool_1405A4C70& Assure();   // 0x00000001405A4C70
    Component_1405884F0& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x00000001405884F0
Component_1405884F0& sub_00000001405884F0(Registry_1405884F0& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_1405884F0& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
