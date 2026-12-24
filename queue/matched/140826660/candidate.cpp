// 0x0000000140826660  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
// A string with its buffer inside it; the capacity's high bit marks the inline buffer.
struct Text_140826660
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x80];                 // 0x18

    Text_140826660()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000007full;
        aBuffer[0] = 0;
    }
    ~Text_140826660()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Tail_140826660 { int aData[7]; };
struct Component_140826660_
{
    Inner_14025D300 sName;                  // 0x000
    Text_140826660 sText;                           // 0x0B8
    Tail_140826660 tTail;                           // 0x150

};

// The copy constructor that the original uses to move the component.
struct Object_140845B40
{
    char aData[0x170];

    Object_140845B40(const Object_140845B40& other);   // 0x0000000140845B40
};

struct Vector_140848A00
{
    Component_140826660_* pBegin;
    Component_140826660_* pEnd;
    Component_140826660_* pCapacity;

    Component_140826660_* sub_0000000140852BB0(Component_140826660_* pWhere, Component_140826660_&& tValue);   // 0x0000000140852BB0

    Component_140826660_& EmplaceBack(Component_140826660_&& tValue)
    {
        Component_140826660_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            ::new ((void*)pWhere) Object_140845B40((const Object_140845B40&)tValue);
            ++pEnd;
            return *pWhere;
        }
        return *sub_0000000140852BB0(pWhere, static_cast<Component_140826660_&&>(tValue));
    }
};

struct Registry_140826660;
struct Delegate_140848A00
{
    void (*pFn)(void* pInstance, Registry_140826660* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_140848A00
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140848A00 tValues;           // 0x38
    Delegate_140848A00* pBegin;         // 0x50
    Delegate_140848A00* pEnd;           // 0x58

    Component_140826660_* Emplace(Registry_140826660* pRegistry, unsigned int nEntity);
    void Publish(Registry_140826660& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140848A00 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140826660& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140848A00 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140826660_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140826660_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_140848A00* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140826660_ Component_140826660;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140826660;
struct Descriptor_140818AF0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140826660
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140826660)(int nOp, const MetaAny_140826660* pAny, void* pOther);
struct Storage_140859090;
void* sub_0000000140859090(int nOp, Storage_140859090* pStorage, void* pOther);   // 0x0000000140859090
struct Descriptor_140818AF0;
Descriptor_140818AF0* sub_0000000140818AF0();   // 0x0000000140818AF0

template <class T>
inline void Swap_140826660(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140826660
{
    AnyVtable_140826660 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140826660()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140826660)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140826660(Component_140826660* pReference)
        : pfnVtable((AnyVtable_140826660)&sub_0000000140859090), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140826660 : BasicAny_140826660
{
    void (*pVtable)();              // 0x18
    const Descriptor_140818AF0* pNode;      // 0x20

    __forceinline MetaAny_140826660() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140826660(Component_140826660* pReference)
        : BasicAny_140826660(pReference), pVtable(&sub_0000000140063C80), pNode((const Descriptor_140818AF0*)sub_0000000140818AF0())
    {
    }
    __forceinline MetaAny_140826660(MetaAny_140826660&& other) : MetaAny_140826660()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_140826660(pVtable, other.pVtable);
        Swap_140826660(pNode, other.pNode);
    }
    __forceinline MetaAny_140826660& operator=(MetaAny_140826660&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_140826660(other.pVtable, pVtable);
        Swap_140826660(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140826660()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_140826660 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_140826660& tReference) { tAny = MetaAny_140826660(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140826660_* Pool_140848A00::Emplace(Registry_140826660* pRegistry, unsigned int nEntity)
{
    {
        Component_140826660_&& tNew = Component_140826660_{};
        Vector_140848A00* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Object_140845B40((const Object_140845B40&)tNew);
            ++v->pEnd;
        }
        else
            v->sub_0000000140852BB0(tValues.pEnd, static_cast<Component_140826660_&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_140848A00* pDelegateEnd = pEnd;
    for (Delegate_140848A00* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140826660
{
    Pool_140848A00& Assure();   // 0x0000000140848A00
    Component_140826660& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140826660
Component_140826660& sub_0000000140826660(Registry_140826660& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_140826660& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
