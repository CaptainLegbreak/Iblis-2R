// 0x0000000140637990  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

struct Array_140639430;
void sub_0000000140639430(Array_140639430* pDst, Array_140639430* pSrc);   // 0x0000000140639430
struct Array_140637990
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char aStorage[0x520];                   // 0x18

    Array_140637990() { nCount = 0; pData = aStorage; nCapacity = 0x8000000000000008ull; }
    Array_140637990(Array_140637990&& tOther)
    {
        pData = aStorage;
        nCount = 0;
        nCapacity = 0x8000000000000008ull;
        sub_0000000140639430((Array_140639430*)this, (Array_140639430*)&tOther);
    }
    ~Array_140637990()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Component_140637990_
{
    bool bField00 = false;                  // 0x00
    float fField04 = 0.5f;                  // 0x04
    float fField08 = 50.0f;                 // 0x08
    int nField0C = 8;                       // 0x0C
    int nField10 = 3;                       // 0x10
    Array_140637990 tArray;                         // 0x18
};

struct Vector_14063B630
{
    Component_140637990_* pBegin;
    Component_140637990_* pEnd;
    Component_140637990_* pCapacity;

    Component_140637990_* sub_000000014063D260(Component_140637990_* pWhere, Component_140637990_&& tValue);   // 0x000000014063D260
};

struct Registry_140637990;
struct Delegate_14063B630
{
    void (*pFn)(void* pInstance, Registry_140637990* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_14063B630
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14063B630 tValues;           // 0x38
    Delegate_14063B630* pBegin;         // 0x50
    Delegate_14063B630* pEnd;           // 0x58

    Component_140637990_* Emplace(Registry_140637990* pRegistry, unsigned int nEntity);
    void Publish(Registry_140637990& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_14063B630 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140637990& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_14063B630 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140637990_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140637990_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_14063B630* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140637990_ Component_140637990;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140637990;
struct Descriptor_140629EA0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140637990
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140637990)(int nOp, const MetaAny_140637990* pAny, void* pOther);
struct Storage_1406411F0;
void* sub_00000001406411F0(int nOp, Storage_1406411F0* pStorage, void* pOther);   // 0x00000001406411F0
struct Object_140629EA0;
Object_140629EA0* sub_0000000140629EA0();   // 0x0000000140629EA0

template <class T>
inline void Swap_140637990(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140637990
{
    AnyVtable_140637990 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140637990()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140637990)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140637990(Component_140637990* pReference)
        : pfnVtable((AnyVtable_140637990)&sub_00000001406411F0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140637990 : BasicAny_140637990
{
    void (*pVtable)();              // 0x18
    const Descriptor_140629EA0* pNode;      // 0x20

    __forceinline MetaAny_140637990() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140637990(Component_140637990* pReference)
        : BasicAny_140637990(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_140629EA0*)sub_0000000140629EA0())
    {
    }
    __forceinline MetaAny_140637990(MetaAny_140637990&& other) : MetaAny_140637990()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140637990(pVtable, other.pVtable);
        Swap_140637990(pNode, other.pNode);
    }
    __forceinline MetaAny_140637990& operator=(MetaAny_140637990&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_140637990(other.pVtable, pVtable);
        Swap_140637990(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140637990()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_140637990 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_140637990& tReference) { tAny = MetaAny_140637990(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140637990_* Pool_14063B630::Emplace(Registry_140637990* pRegistry, unsigned int nEntity)
{
    {
        Component_140637990_&& tNew = Component_140637990_{};
        Vector_14063B630* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_140637990_(static_cast<Component_140637990_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_000000014063D260(tValues.pEnd, static_cast<Component_140637990_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_14063B630* pDelegateEnd = pEnd;
    for (Delegate_14063B630* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140637990
{
    Pool_14063B630& Assure();   // 0x000000014063B630
    Component_140637990& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140637990
Component_140637990& sub_0000000140637990(Registry_140637990& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140637990& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
