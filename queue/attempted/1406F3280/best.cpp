// 0x00000001406F3280  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
#include <new>
#include <cstring>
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
struct String_1406F3280
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x30];                 // 0x18

    String_1406F3280()
    {
        pData = aBuffer; nCapacity = (long long)0x800000000000002full; aBuffer[0] = 0; nSize = 0;
    }
    String_1406F3280(String_1406F3280&& tOther);   // 0x00000001401B0520
    ~String_1406F3280()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Vector3_1406F3280
{
    float x, y, z;
};
struct Component_1406F3280_
{
    String_1406F3280 sName;                 // 0x00
    Vector3_1406F3280 tFirst;                       // 0x48
    Vector3_1406F3280 tSecond;                      // 0x54
};

struct Vector_1405A5280
{
    Component_1406F3280_* pBegin;
    Component_1406F3280_* pEnd;
    Component_1406F3280_* pCapacity;

    Component_1406F3280_* sub_00000001406FC040(Component_1406F3280_* pWhere, Component_1406F3280_&& tValue);   // 0x00000001406FC040

    Component_1406F3280_& EmplaceBack(Component_1406F3280_&& tValue)
    {
        Component_1406F3280_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Component_1406F3280_(static_cast<Component_1406F3280_&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *sub_00000001406FC040(pWhere, static_cast<Component_1406F3280_&&>(tValue));
    }
};

struct Registry_1406F3280;
struct Delegate_1405A5280
{
    void (*pFn)(void* pInstance, Registry_1406F3280* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1405A5280
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1405A5280 tValues;           // 0x38
    Delegate_1405A5280* pBegin;         // 0x50
    Delegate_1405A5280* pEnd;           // 0x58

    Component_1406F3280_* Emplace(Registry_1406F3280* pRegistry, unsigned int nEntity);
    void Publish(Registry_1406F3280& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1405A5280 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_1406F3280& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1405A5280 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_1406F3280_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_1406F3280_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_1405A5280* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_1406F3280_ Component_1406F3280;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1406F3280;
struct Descriptor_1406E6A90
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1406F3280
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1406F3280)(int nOp, const MetaAny_1406F3280* pAny, void* pOther);
struct Storage_1407008B0;
void* sub_00000001407008B0(int nOp, Storage_1407008B0* pStorage, void* pOther);   // 0x00000001407008B0
struct Object_1406E6A90;
Object_1406E6A90* sub_00000001406E6A90();   // 0x00000001406E6A90

template <class T>
inline void Swap_1406F3280(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1406F3280
{
    AnyVtable_1406F3280 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1406F3280()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1406F3280)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1406F3280(Component_1406F3280* pReference)
        : pfnVtable((AnyVtable_1406F3280)&sub_00000001407008B0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1406F3280 : BasicAny_1406F3280
{
    void (*pVtable)();              // 0x18
    const Descriptor_1406E6A90* pNode;      // 0x20

    __forceinline MetaAny_1406F3280() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1406F3280(Component_1406F3280* pReference)
        : BasicAny_1406F3280(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_1406E6A90*)sub_00000001406E6A90())
    {
    }
    __forceinline MetaAny_1406F3280(MetaAny_1406F3280&& other) : MetaAny_1406F3280()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_1406F3280(pVtable, other.pVtable);
        Swap_1406F3280(pNode, other.pNode);
    }
    __forceinline MetaAny_1406F3280& operator=(MetaAny_1406F3280&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_1406F3280(other.pVtable, pVtable);
        Swap_1406F3280(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1406F3280()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_1406F3280 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_1406F3280& tReference) { tAny = MetaAny_1406F3280(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_1406F3280_* Pool_1405A5280::Emplace(Registry_1406F3280* pRegistry, unsigned int nEntity)
{
    {
        Component_1406F3280_ tNew{};
        Vector_1405A5280* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_1406F3280_(static_cast<Component_1406F3280_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001406FC040(tValues.pEnd, static_cast<Component_1406F3280_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_1405A5280* pDelegateEnd = pEnd;
    for (Delegate_1405A5280* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_1406F3280
{
    Pool_1405A5280& Assure();   // 0x00000001405A5280
    Component_1406F3280& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x00000001406F3280
Component_1406F3280& sub_00000001406F3280(Registry_1406F3280& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_1406F3280& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
