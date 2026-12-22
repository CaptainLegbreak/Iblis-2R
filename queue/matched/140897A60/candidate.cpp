// 0x0000000140897A60  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
// A string with its buffer inside it; the capacity's high bit marks the inline buffer.
struct Text_140897A60
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x80];                 // 0x18

    Text_140897A60()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000007full;
        aBuffer[0] = 0;
    }
    ~Text_140897A60()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Tail_140897A60 { int aData[7]; };
struct Component_140897A60_
{
    Inner_1402A5050 sName;                  // 0x000
    Text_140897A60 sText;                           // 0x0B8
    Tail_140897A60 tTail;                           // 0x150

};

// The copy constructor that the original uses to move the component.
struct Object_1408B6FC0
{
    char aData[0x170];

    Object_1408B6FC0(const Object_1408B6FC0& other);   // 0x00000001408B6FC0
};

struct Vector_1408B9F00
{
    Component_140897A60_* pBegin;
    Component_140897A60_* pEnd;
    Component_140897A60_* pCapacity;

    Component_140897A60_* sub_00000001408C40B0(Component_140897A60_* pWhere, Component_140897A60_&& tValue);   // 0x00000001408C40B0

    Component_140897A60_& EmplaceBack(Component_140897A60_&& tValue)
    {
        Component_140897A60_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            ::new ((void*)pWhere) Object_1408B6FC0((const Object_1408B6FC0&)tValue);
            ++pEnd;
            return *pWhere;
        }
        return *sub_00000001408C40B0(pWhere, static_cast<Component_140897A60_&&>(tValue));
    }
};

struct Registry_140897A60;
struct Delegate_1408B9F00
{
    void (*pFn)(void* pInstance, Registry_140897A60* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1408B9F00
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1408B9F00 tValues;           // 0x38
    Delegate_1408B9F00* pBegin;         // 0x50
    Delegate_1408B9F00* pEnd;           // 0x58

    Component_140897A60_* Emplace(Registry_140897A60* pRegistry, unsigned int nEntity);
    void Publish(Registry_140897A60& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1408B9F00 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140897A60& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1408B9F00 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140897A60_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140897A60_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_1408B9F00* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140897A60_ Component_140897A60;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140897A60;
struct Descriptor_140889E90
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140897A60
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140897A60)(int nOp, const MetaAny_140897A60* pAny, void* pOther);
struct Storage_1408CA590;
void* sub_00000001408CA590(int nOp, Storage_1408CA590* pStorage, void* pOther);   // 0x00000001408CA590
struct Descriptor_140889E90;
Descriptor_140889E90* sub_0000000140889E90();   // 0x0000000140889E90

template <class T>
inline void Swap_140897A60(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140897A60
{
    AnyVtable_140897A60 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140897A60()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140897A60)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140897A60(Component_140897A60* pReference)
        : pfnVtable((AnyVtable_140897A60)&sub_00000001408CA590), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140897A60 : BasicAny_140897A60
{
    void (*pVtable)();              // 0x18
    const Descriptor_140889E90* pNode;      // 0x20

    __forceinline MetaAny_140897A60() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140897A60(Component_140897A60* pReference)
        : BasicAny_140897A60(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_140889E90*)sub_0000000140889E90())
    {
    }
    __forceinline MetaAny_140897A60(MetaAny_140897A60&& other) : MetaAny_140897A60()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140897A60(pVtable, other.pVtable);
        Swap_140897A60(pNode, other.pNode);
    }
    __forceinline MetaAny_140897A60& operator=(MetaAny_140897A60&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_140897A60(other.pVtable, pVtable);
        Swap_140897A60(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140897A60()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_140897A60 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_140897A60& tReference) { tAny = MetaAny_140897A60(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140897A60_* Pool_1408B9F00::Emplace(Registry_140897A60* pRegistry, unsigned int nEntity)
{
    {
        Component_140897A60_&& tNew = Component_140897A60_{};
        Vector_1408B9F00* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Object_1408B6FC0((const Object_1408B6FC0&)tNew);
            ++v->pEnd;
        }
        else
            v->sub_00000001408C40B0(tValues.pEnd, static_cast<Component_140897A60_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_1408B9F00* pDelegateEnd = pEnd;
    for (Delegate_1408B9F00* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140897A60
{
    Pool_1408B9F00& Assure();   // 0x00000001408B9F00
    Component_140897A60& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140897A60
Component_140897A60& sub_0000000140897A60(Registry_140897A60& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140897A60& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
