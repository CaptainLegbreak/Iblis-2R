#include <intrin.h>
// 0x0000000140634670  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

typedef __m128 G;
extern const G g_00000001418250C0;   // 0x00000001418250C0
extern const G g_0000000141822E80;   // 0x0000000141822E80
extern const G g_0000000141824DD0;   // 0x0000000141824DD0
struct Vec4 { G v; Vec4(const G& g) : v(g) {} };
struct Head { bool bField00 = false; float fField04 = 0.0f; float fField08 = -32.17405f; float fField0C = 0.0f; };
struct Tail { float a50[2] = { 0.0f, 0.0f }; float fField58 = 0.7f; bool bField5C = true; };
struct Component_140634670_
{
    bool bField00 = false; float fField04 = 0.0f; float fField08 = -32.17405f; float fField0C = 0.0f;
    Vec4 t10{ g_00000001418250C0 };
    Vec4 t20{ g_0000000141822E80 };
    Vec4 t30{ g_0000000141824DD0 };
    Vec4 t40{ g_0000000141822E80 };
    float fField50 = 0.0f; float fField54 = 0.0f; float fField58 = 0.7f; bool bField5C = true;
};

struct Vector_14063A300
{
    Component_140634670_* pBegin;
    Component_140634670_* pEnd;
    Component_140634670_* pCapacity;

    Component_140634670_* sub_000000014063D800(Component_140634670_* pWhere, Component_140634670_&& tValue);   // 0x000000014063D800
};

struct Registry_140634670;
struct Delegate_14063A300
{
    void (*pFn)(void* pInstance, Registry_140634670* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_14063A300
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14063A300 tValues;           // 0x38
    Delegate_14063A300* pBegin;         // 0x50
    Delegate_14063A300* pEnd;           // 0x58

    Component_140634670_* Emplace(Registry_140634670* pRegistry, unsigned int nEntity);
    void Publish(Registry_140634670& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_14063A300 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140634670& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_14063A300 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140634670_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140634670_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_14063A300* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140634670_ Component_140634670;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140634670;
struct Descriptor_140629B70
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140634670
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140634670)(int nOp, const MetaAny_140634670* pAny, void* pOther);
struct Storage_14063FCA0;
void* sub_000000014063FCA0(int nOp, Storage_14063FCA0* pStorage, void* pOther);   // 0x000000014063FCA0
struct Object_140629B70;
Object_140629B70* sub_0000000140629B70();   // 0x0000000140629B70

template <class T>
inline void Swap_140634670(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140634670
{
    AnyVtable_140634670 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140634670()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140634670)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140634670(Component_140634670* pReference)
        : pfnVtable((AnyVtable_140634670)&sub_000000014063FCA0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140634670 : BasicAny_140634670
{
    void (*pVtable)();              // 0x18
    const Descriptor_140629B70* pNode;      // 0x20

    __forceinline MetaAny_140634670() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140634670(Component_140634670* pReference)
        : BasicAny_140634670(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_140629B70*)sub_0000000140629B70())
    {
    }
    __forceinline MetaAny_140634670(MetaAny_140634670&& other) : MetaAny_140634670()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140634670(pVtable, other.pVtable);
        Swap_140634670(pNode, other.pNode);
    }
    __forceinline MetaAny_140634670& operator=(MetaAny_140634670&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_140634670(other.pVtable, pVtable);
        Swap_140634670(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140634670()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_140634670 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_140634670& tReference) { tAny = MetaAny_140634670(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140634670_* Pool_14063A300::Emplace(Registry_140634670* pRegistry, unsigned int nEntity)
{
    {
        Component_140634670_&& tNew = Component_140634670_{};
        Vector_14063A300* v = &tValues;
        Component_140634670_* pWhere = v->pEnd;
        if (pWhere != tValues.pCapacity)
        {
            ::new ((void*)pWhere) Component_140634670_(static_cast<Component_140634670_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_000000014063D800(pWhere, static_cast<Component_140634670_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_14063A300* pDelegateEnd = pEnd;
    for (Delegate_14063A300* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140634670
{
    Pool_14063A300& Assure();   // 0x000000014063A300
    Component_140634670& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140634670
Component_140634670& sub_0000000140634670(Registry_140634670& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140634670& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
