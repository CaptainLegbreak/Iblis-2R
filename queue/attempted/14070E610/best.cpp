// 0x000000014070E610  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190
struct Element_14057DA40
{
    char _unk0x00[0x10];
};
struct Member38_14057E040
{
    Element_14057DA40* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20
struct Component_14070E610_
{
    Member38_14057E040 tArray;              // 0x00
    Element_14057DA40 aStorage[16];         // 0x18

    Component_14070E610_() { tArray.nCount = 0; tArray.pData = aStorage; tArray.nCapacity = 0x8000000000000010ull; }
    Component_14070E610_(Component_14070E610_&& tOther)
    {
        tArray.pData = aStorage; tArray.nCapacity = 0x8000000000000010ull; tArray.nCount = 0;
        sub_000000014057ED20(&tArray, &tOther.tArray);
    }
    ~Component_14070E610_()
    {
        sub_0000000140548190((SharedPtr_140548190*)tArray.pData, (SharedPtr_140548190*)(tArray.pData + tArray.nCount));
        if (tArray.nCapacity >= 0)
        {
            void* pMemory = tArray.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            tArray.pData = nullptr;
        }
    }
};

struct Vector_14070F470
{
    Component_14070E610_* pBegin;
    Component_14070E610_* pEnd;
    Component_14070E610_* pCapacity;

    Component_14070E610_* sub_00000001407104D0(Component_14070E610_* pWhere, Component_14070E610_&& tValue);   // 0x00000001407104D0

    Component_14070E610_& EmplaceBack(Component_14070E610_&& tValue)
    {
        Component_14070E610_* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Component_14070E610_(static_cast<Component_14070E610_&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *sub_00000001407104D0(pWhere, static_cast<Component_14070E610_&&>(tValue));
    }
};

struct Registry_14070E610;
struct Delegate_14070F470
{
    void (*pFn)(void* pInstance, Registry_14070E610* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_14070F470
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14070F470 tValues;           // 0x38
    Delegate_14070F470* pBegin;         // 0x50
    Delegate_14070F470* pEnd;           // 0x58

    Component_14070E610_* Emplace(Registry_14070E610* pRegistry, unsigned int nEntity);
    void Publish(Registry_14070E610& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_14070F470 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_14070E610& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_14070F470 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_14070E610_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_14070E610_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_14070F470* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_14070E610_ Component_14070E610;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_14070E610;
struct Descriptor_1406E6DC0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14070E610
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14070E610)(int nOp, const MetaAny_14070E610* pAny, void* pOther);
struct Storage_1407112B0;
void* sub_00000001407112B0(int nOp, Storage_1407112B0* pStorage, void* pOther);   // 0x00000001407112B0
struct Object_1406E6DC0;
Object_1406E6DC0* sub_00000001406E6DC0();   // 0x00000001406E6DC0

template <class T>
inline void Swap_14070E610(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14070E610
{
    AnyVtable_14070E610 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14070E610()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14070E610)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14070E610(Component_14070E610* pReference)
        : pfnVtable((AnyVtable_14070E610)&sub_00000001407112B0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14070E610 : BasicAny_14070E610
{
    void (*pVtable)();              // 0x18
    const Descriptor_1406E6DC0* pNode;      // 0x20

    __forceinline MetaAny_14070E610() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14070E610(Component_14070E610* pReference)
        : BasicAny_14070E610(pReference), pVtable(&sub_000000014005F410), pNode((const Descriptor_1406E6DC0*)sub_00000001406E6DC0())
    {
    }
    __forceinline MetaAny_14070E610(MetaAny_14070E610&& other) : MetaAny_14070E610()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_14070E610(pVtable, other.pVtable);
        Swap_14070E610(pNode, other.pNode);
    }
    __forceinline MetaAny_14070E610& operator=(MetaAny_14070E610&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_14070E610(other.pVtable, pVtable);
        Swap_14070E610(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14070E610()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_14070E610 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_14070E610& tReference) { tAny = MetaAny_14070E610(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_14070E610_* Pool_14070F470::Emplace(Registry_14070E610* pRegistry, unsigned int nEntity)
{
    {
        Component_14070E610_ tNew{};
        Vector_14070F470* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_14070E610_(static_cast<Component_14070E610_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001407104D0(tValues.pEnd, static_cast<Component_14070E610_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_14070F470* pDelegateEnd = pEnd;
    for (Delegate_14070F470* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_14070E610
{
    Pool_14070F470& Assure();   // 0x000000014070F470
    Component_14070E610& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x000000014070E610
Component_14070E610& sub_000000014070E610(Registry_14070E610& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_14070E610& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
