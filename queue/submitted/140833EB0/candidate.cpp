// 0x0000000140833EB0  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
        nSize = 0;
        aBuffer[0] = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000009aull;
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
struct Component_140833EB0_
{
    Inner_1402A5050 sName;                  // 0x00
    int nFieldB8 = 0;                       // 0xB8
    int nFieldBC = 0;                       // 0xBC
    int nFieldC0 = 0;                       // 0xC0
    bool bFieldC4 = false;                  // 0xC4
    bool bFieldC5 = false;                  // 0xC5
    bool bFieldC6 = true;                   // 0xC6
};

struct Vector_1406F8E90
{
    Component_140833EB0_* pBegin;
    Component_140833EB0_* pEnd;
    Component_140833EB0_* pCapacity;

    void sub_0000000140838E80(Component_140833EB0_&& tValue);   // 0x0000000140838E80
};

struct Registry_140833EB0;
struct Delegate_1406F8E90
{
    void (*pFn)(void* pInstance, Registry_140833EB0* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_1406F8E90
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1406F8E90 tValues;           // 0x38
    Delegate_1406F8E90* pBegin;         // 0x50
    Delegate_1406F8E90* pEnd;           // 0x58

    Component_140833EB0_* Emplace(Registry_140833EB0* pRegistry, unsigned int nEntity);
    void Publish(Registry_140833EB0& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1406F8E90 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140833EB0& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1406F8E90 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140833EB0_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140833EB0_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_1406F8E90* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140833EB0_ Component_140833EB0;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140833EB0;
struct Descriptor_14082D2A0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140833EB0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140833EB0)(int nOp, const MetaAny_140833EB0* pAny, void* pOther);
struct Storage_14083D060;
void* sub_000000014083D060(int nOp, Storage_14083D060* pStorage, void* pOther);   // 0x000000014083D060
struct Object_14082D2A0;
Object_14082D2A0* sub_000000014082D2A0();   // 0x000000014082D2A0

template <class T>
inline void Swap_140833EB0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140833EB0
{
    AnyVtable_140833EB0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140833EB0()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140833EB0)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140833EB0(Component_140833EB0* pReference)
        : pfnVtable((AnyVtable_140833EB0)&sub_000000014083D060), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140833EB0 : BasicAny_140833EB0
{
    void (*pVtable)();              // 0x18
    const Descriptor_14082D2A0* pNode;      // 0x20

    __forceinline MetaAny_140833EB0() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140833EB0(Component_140833EB0* pReference)
        : BasicAny_140833EB0(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_14082D2A0*)sub_000000014082D2A0())
    {
    }
    __forceinline MetaAny_140833EB0(MetaAny_140833EB0&& other) : MetaAny_140833EB0()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140833EB0(pVtable, other.pVtable);
        Swap_140833EB0(pNode, other.pNode);
    }
    __forceinline MetaAny_140833EB0& operator=(MetaAny_140833EB0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_140833EB0(other.pVtable, pVtable);
        Swap_140833EB0(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140833EB0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_140833EB0 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_140833EB0& tReference) { tAny = MetaAny_140833EB0(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140833EB0_* Pool_1406F8E90::Emplace(Registry_140833EB0* pRegistry, unsigned int nEntity)
{
    tValues.sub_0000000140838E80(Component_140833EB0_{});
    sub_00000001405394F0(this, nEntity);
    Delegate_1406F8E90* pDelegateEnd = pEnd;
    for (Delegate_1406F8E90* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140833EB0
{
    Pool_1406F8E90& Assure();   // 0x00000001406F8E90
    Component_140833EB0& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140833EB0
Component_140833EB0& sub_0000000140833EB0(Registry_140833EB0& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140833EB0& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
