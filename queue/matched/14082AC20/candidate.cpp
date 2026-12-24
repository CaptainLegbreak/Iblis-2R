// 0x000000014082AC20  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000003Full;
        aBuffer[0] = 0;
    }
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_140849620
{
    Inner_1404B0A80* pBegin;
    Inner_1404B0A80* pEnd;
    Inner_1404B0A80* pCapacity;

    Inner_1404B0A80* EmplaceReallocate(Inner_1404B0A80* pWhere, Inner_1404B0A80&& tValue);   // 0x0000000140852590

    Inner_1404B0A80& Unused(Inner_1404B0A80&& tValue)
    {
        new (pEnd) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(tValue));
        Inner_1404B0A80& tResult = *pEnd;
        ++pEnd;
        return tResult;
    }
    Inner_1404B0A80& EmplaceBack(Inner_1404B0A80&& tValue)
    {
        Inner_1404B0A80* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *EmplaceReallocate(pWhere, static_cast<Inner_1404B0A80&&>(tValue));
    }
};

struct Registry_14082AC20;
struct Delegate_140849620
{
    void (*pFn)(void* pInstance, Registry_14082AC20* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of strings: a paged sparse set of entities with one string per entity, and the delegates told when one
// is added.
struct Pool_140849620
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140849620 tValues;           // 0x38
    Delegate_140849620* pBegin;         // 0x50
    Delegate_140849620* pEnd;           // 0x58

    Inner_1404B0A80* Emplace(Registry_14082AC20* pRegistry, unsigned int nEntity);
    void Publish(Registry_14082AC20& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140849620 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_14082AC20& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140849620 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Inner_1404B0A80& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Inner_1404B0A80& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_140849620* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Inner_1404B0A80 Component_14082AC20;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_14082AC20;
struct Descriptor_140818270
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14082AC20
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14082AC20)(int nOp, const MetaAny_14082AC20* pAny, void* pOther);
struct Storage_140859CF0;
void* sub_0000000140859CF0(int nOp, Storage_140859CF0* pStorage, void* pOther);   // 0x0000000140859CF0
struct Descriptor_140818270;
Descriptor_140818270* sub_0000000140818270();   // 0x0000000140818270

template <class T>
inline void Swap_14082AC20(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14082AC20
{
    AnyVtable_14082AC20 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14082AC20()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14082AC20)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14082AC20(Component_14082AC20* pReference)
        : pfnVtable((AnyVtable_14082AC20)&sub_0000000140859CF0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14082AC20 : BasicAny_14082AC20
{
    void (*pVtable)();              // 0x18
    const Descriptor_140818270* pNode;      // 0x20

    __forceinline MetaAny_14082AC20() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14082AC20(Component_14082AC20* pReference)
        : BasicAny_14082AC20(pReference), pVtable(&sub_0000000140063C80), pNode(sub_0000000140818270())
    {
    }
    __forceinline MetaAny_14082AC20(MetaAny_14082AC20&& other) : MetaAny_14082AC20()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_14082AC20(pVtable, other.pVtable);
        Swap_14082AC20(pNode, other.pNode);
    }
    __forceinline MetaAny_14082AC20& operator=(MetaAny_14082AC20&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_14082AC20(other.pVtable, pVtable);
        Swap_14082AC20(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14082AC20()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_14082AC20 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_14082AC20& tReference) { tAny = MetaAny_14082AC20(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty string for nEntity, tells the delegates and returns the new string.
inline Inner_1404B0A80* Pool_140849620::Emplace(Registry_14082AC20* pRegistry, unsigned int nEntity)
{
    {
        Inner_1404B0A80 tNew;
        Vector_140849620* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(tNew));
            ++v->pEnd;
        }
        else
            v->EmplaceReallocate(tValues.pEnd, static_cast<Inner_1404B0A80&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_140849620* pDelegateEnd = pEnd;
    for (Delegate_140849620* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_14082AC20
{
    Pool_140849620& Assure();   // 0x0000000140849620
      Component_14082AC20& Emplace(  unsigned int   nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x000000014082AC20
Component_14082AC20& sub_000000014082AC20(Registry_14082AC20& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_14082AC20& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
