// 0x000000014069E540  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
struct String_14069E540
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x30];                 // 0x18

    String_14069E540()
    {
        nSize = 0;
        aBuffer[0] = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000002full;
    }
};
struct Object_140172910;
void sub_0000000140172910(Object_140172910* pElement);   // 0x0000000140172910
struct Component_14069E540_
{
    void* pFirst = nullptr;                 // 0x00
    void* pSecond = nullptr;                // 0x08
    int nField10 = 0;                       // 0x10
    void* pField18 = nullptr;               // 0x18
    int nField20 = 0;                       // 0x20
    String_14069E540 tFirstMember;                  // 0x28
    String_14069E540 tSecondMember;                 // 0x70
    String_14069E540 tThirdMember;                  // 0xB8
    float fField100 = 0;                    // 0x100
    float fField104 = 0;                    // 0x104
    bool bField108 = false;                 // 0x108

    ~Component_14069E540_() { sub_0000000140172910((Object_140172910*)this); }
};

struct Object_140172870;
Object_140172870* sub_0000000140172870(Object_140172870* pThis, Object_140172870* pOther);   // 0x0000000140172870

struct Vector_140173C70
{
    Component_14069E540_* pBegin;
    Component_14069E540_* pEnd;
    Component_14069E540_* pCapacity;

    Component_14069E540_* sub_000000014068EDA0(Component_14069E540_* pWhere, Component_14069E540_&& tValue);   // 0x000000014068EDA0
};

struct Registry_14069E540;
struct Delegate_140173C70
{
    void (*pFn)(void* pInstance, Registry_14069E540* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_140173C70
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140173C70 tValues;           // 0x38
    Delegate_140173C70* pBegin;         // 0x50
    Delegate_140173C70* pEnd;           // 0x58

    Component_14069E540_* Emplace(Registry_14069E540* pRegistry, unsigned int nEntity);
    void Publish(Registry_14069E540& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140173C70 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_14069E540& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140173C70 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_14069E540_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_14069E540_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_140173C70* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_14069E540_ Component_14069E540;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_14069E540;
struct Descriptor_140676F70
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14069E540
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14069E540)(int nOp, const MetaAny_14069E540* pAny, void* pOther);
struct Storage_1406A13F0;
void* sub_00000001406A13F0(int nOp, Storage_1406A13F0* pStorage, void* pOther);   // 0x00000001406A13F0
struct Object_140676F70;
Object_140676F70* sub_0000000140676F70();   // 0x0000000140676F70

template <class T>
inline void Swap_14069E540(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14069E540
{
    AnyVtable_14069E540 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14069E540()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14069E540)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14069E540(Component_14069E540* pReference)
        : pfnVtable((AnyVtable_14069E540)&sub_00000001406A13F0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14069E540 : BasicAny_14069E540
{
    void (*pVtable)();              // 0x18
    const Descriptor_140676F70* pNode;      // 0x20

    __forceinline MetaAny_14069E540() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14069E540(Component_14069E540* pReference)
        : BasicAny_14069E540(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_140676F70*)sub_0000000140676F70())
    {
    }
    __forceinline MetaAny_14069E540(MetaAny_14069E540&& other) : MetaAny_14069E540()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_14069E540(pVtable, other.pVtable);
        Swap_14069E540(pNode, other.pNode);
    }
    __forceinline MetaAny_14069E540& operator=(MetaAny_14069E540&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_14069E540(other.pVtable, pVtable);
        Swap_14069E540(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14069E540()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_14069E540 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_14069E540& tReference) { tAny = MetaAny_14069E540(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_14069E540_* Pool_140173C70::Emplace(Registry_14069E540* pRegistry, unsigned int nEntity)
{
    {
        Component_14069E540_&& tNew = Component_14069E540_{};
        Vector_140173C70* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            sub_0000000140172870((Object_140172870*)tValues.pEnd, (Object_140172870*)&tNew);
            ++v->pEnd;
        }
        else
            v->sub_000000014068EDA0(tValues.pEnd, static_cast<Component_14069E540_&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_140173C70* pDelegateEnd = pEnd;
    for (Delegate_140173C70* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_14069E540
{
    Pool_140173C70& Assure();   // 0x0000000140173C70
    Component_14069E540& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x000000014069E540
Component_14069E540& sub_000000014069E540(Registry_14069E540& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_14069E540& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
