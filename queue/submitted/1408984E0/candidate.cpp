// 0x00000001408984E0  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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
struct Component_1408984E0_
{
    Inner_1402A5050 sName;                  // 0x00
    bool bFieldB8 = false;                  // 0xB8
};

struct Vector_140592A40
{
    Component_1408984E0_* pBegin;
    Component_1408984E0_* pEnd;
    Component_1408984E0_* pCapacity;

    void sub_00000001408C16D0(Component_1408984E0_&& tValue);   // 0x00000001408C16D0
};

struct Registry_1408984E0;
struct Delegate_140592A40
{
    void (*pFn)(void* pInstance, Registry_1408984E0* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_140592A40
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140592A40 tValues;           // 0x38
    Delegate_140592A40* pBegin;         // 0x50
    Delegate_140592A40* pEnd;           // 0x58

    Component_1408984E0_* Emplace(Registry_1408984E0* pRegistry, unsigned int nEntity);
    void Publish(Registry_1408984E0& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140592A40 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_1408984E0& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140592A40 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_1408984E0_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_1408984E0_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_140592A40* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_1408984E0_ Component_1408984E0;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1408984E0;
struct Descriptor_140889D80
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1408984E0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1408984E0)(int nOp, const MetaAny_1408984E0* pAny, void* pOther);
struct Storage_1408CA740;
void* sub_00000001408CA740(int nOp, Storage_1408CA740* pStorage, void* pOther);   // 0x00000001408CA740
struct Descriptor_140889D80;
Descriptor_140889D80* sub_0000000140889D80();   // 0x0000000140889D80

template <class T>
inline void Swap_1408984E0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1408984E0
{
    AnyVtable_1408984E0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1408984E0()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1408984E0)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1408984E0(Component_1408984E0* pReference)
        : pfnVtable((AnyVtable_1408984E0)&sub_00000001408CA740), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1408984E0 : BasicAny_1408984E0
{
    void (*pVtable)();              // 0x18
    const Descriptor_140889D80* pNode;      // 0x20

    __forceinline MetaAny_1408984E0() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1408984E0(Component_1408984E0* pReference)
        : BasicAny_1408984E0(pReference), pVtable(&sub_000000014005F410), pNode(sub_0000000140889D80())
    {
    }
    __forceinline MetaAny_1408984E0(MetaAny_1408984E0&& other) : MetaAny_1408984E0()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_1408984E0(pVtable, other.pVtable);
        Swap_1408984E0(pNode, other.pNode);
    }
    __forceinline MetaAny_1408984E0& operator=(MetaAny_1408984E0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_1408984E0(other.pVtable, pVtable);
        Swap_1408984E0(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1408984E0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_1408984E0 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_1408984E0& tReference) { tAny = MetaAny_1408984E0(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_1408984E0_* Pool_140592A40::Emplace(Registry_1408984E0* pRegistry, unsigned int nEntity)
{
    tValues.sub_00000001408C16D0(Component_1408984E0_{});
    sub_00000001405394F0(this, nEntity);
    Delegate_140592A40* pDelegateEnd = pEnd;
    for (Delegate_140592A40* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_1408984E0
{
    Pool_140592A40& Assure();   // 0x0000000140592A40
    Component_1408984E0& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x00000001408984E0
Component_1408984E0& sub_00000001408984E0(Registry_1408984E0& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_1408984E0& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
