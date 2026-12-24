// 0x00000001407C2D70  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
        nSize = 0;
        aBuffer[0] = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000009aull;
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
struct Component_1407C2D70_
{
    Inner_14025D300 sName;                  // 0x00
    int nFieldB8 = 0;                       // 0xB8
    int nFieldBC = 0;                       // 0xBC
    int nFieldC0 = 0;                       // 0xC0
    bool bFieldC4 = false;                  // 0xC4
    bool bFieldC5 = false;                  // 0xC5
    bool bFieldC6 = true;                   // 0xC6
};

struct Vector_140689260
{
    Component_1407C2D70_* pBegin;
    Component_1407C2D70_* pEnd;
    Component_1407C2D70_* pCapacity;

    void sub_00000001407C7CC0(Component_1407C2D70_&& tValue);   // 0x00000001407C7CC0
};

struct Registry_1407C2D70;
struct Delegate_140689260
{
    void (*pFn)(void* pInstance, Registry_1407C2D70* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_140689260
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140689260 tValues;           // 0x38
    Delegate_140689260* pBegin;         // 0x50
    Delegate_140689260* pEnd;           // 0x58

    Component_1407C2D70_* Emplace(Registry_1407C2D70* pRegistry, unsigned int nEntity);
    void Publish(Registry_1407C2D70& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140689260 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_1407C2D70& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140689260 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_1407C2D70_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_1407C2D70_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_140689260* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_1407C2D70_ Component_1407C2D70;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_1407C2D70;
struct Descriptor_1407BC160
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1407C2D70
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1407C2D70)(int nOp, const MetaAny_1407C2D70* pAny, void* pOther);
struct Storage_1407CBEA0;
void* sub_00000001407CBEA0(int nOp, Storage_1407CBEA0* pStorage, void* pOther);   // 0x00000001407CBEA0
struct Object_1407BC160;
Object_1407BC160* sub_00000001407BC160();   // 0x00000001407BC160

template <class T>
inline void Swap_1407C2D70(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1407C2D70
{
    AnyVtable_1407C2D70 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1407C2D70()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1407C2D70)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1407C2D70(Component_1407C2D70* pReference)
        : pfnVtable((AnyVtable_1407C2D70)&sub_00000001407CBEA0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1407C2D70 : BasicAny_1407C2D70
{
    void (*pVtable)();              // 0x18
    const Descriptor_1407BC160* pNode;      // 0x20

    __forceinline MetaAny_1407C2D70() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1407C2D70(Component_1407C2D70* pReference)
        : BasicAny_1407C2D70(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_1407BC160*)sub_00000001407BC160())
    {
    }
    __forceinline MetaAny_1407C2D70(MetaAny_1407C2D70&& other) : MetaAny_1407C2D70()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_1407C2D70(pVtable, other.pVtable);
        Swap_1407C2D70(pNode, other.pNode);
    }
    __forceinline MetaAny_1407C2D70& operator=(MetaAny_1407C2D70&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_1407C2D70(other.pVtable, pVtable);
        Swap_1407C2D70(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1407C2D70()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_1407C2D70 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_1407C2D70& tReference) { tAny = MetaAny_1407C2D70(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_1407C2D70_* Pool_140689260::Emplace(Registry_1407C2D70* pRegistry, unsigned int nEntity)
{
    tValues.sub_00000001407C7CC0(Component_1407C2D70_{});
    sub_00000001404CAC50(this, nEntity);
    Delegate_140689260* pDelegateEnd = pEnd;
    for (Delegate_140689260* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_1407C2D70
{
    Pool_140689260& Assure();   // 0x0000000140689260
    Component_1407C2D70& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x00000001407C2D70
Component_1407C2D70& sub_00000001407C2D70(Registry_1407C2D70& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_1407C2D70& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
