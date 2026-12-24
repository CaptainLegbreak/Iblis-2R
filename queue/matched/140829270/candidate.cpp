// 0x0000000140829270  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

// A string with a 155-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14025D300
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0xA0];                 // 0x18

    Inner_14025D300()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000009aull;
        aBuffer[0] = 0;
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

struct Vector_140849150
{
    Inner_14025D300* pBegin;
    Inner_14025D300* pEnd;
    Inner_14025D300* pCapacity;

    Inner_14025D300* sub_0000000140852740(Inner_14025D300* pWhere, Inner_14025D300&& tValue);   // 0x0000000140852740

    Inner_14025D300& Unused(Inner_14025D300&& tValue)
    {
        new (pEnd) Inner_14025D300(static_cast<Inner_14025D300&&>(tValue));
        Inner_14025D300& tResult = *pEnd;
        ++pEnd;
        return tResult;
    }
    Inner_14025D300& EmplaceBack(Inner_14025D300&& tValue)
    {
        Inner_14025D300* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Inner_14025D300(static_cast<Inner_14025D300&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *sub_0000000140852740(pWhere, static_cast<Inner_14025D300&&>(tValue));
    }
};

struct Registry_140829270;
struct Delegate_140849150
{
    void (*pFn)(void* pInstance, Registry_140829270* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of strings: a paged sparse set of entities with one string per entity, and the delegates told when one
// is added.
struct Pool_140849150
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140849150 tValues;           // 0x38
    Delegate_140849150* pBegin;         // 0x50
    Delegate_140849150* pEnd;           // 0x58

    Inner_14025D300* Emplace(Registry_140829270* pRegistry, unsigned int nEntity);
    void Publish(Registry_140829270& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_140849150 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140829270& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_140849150 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Inner_14025D300& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Inner_14025D300& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001404CAC50(Pool_140849150* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Inner_14025D300 Component_140829270;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140829270;
struct Descriptor_140818490
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140829270
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140829270)(int nOp, const MetaAny_140829270* pAny, void* pOther);
struct Storage_140859830;
void* sub_0000000140859830(int nOp, Storage_140859830* pStorage, void* pOther);   // 0x0000000140859830
struct Descriptor_140818490;
Descriptor_140818490* sub_0000000140818490();   // 0x0000000140818490

template <class T>
inline void Swap_140829270(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140829270
{
    AnyVtable_140829270 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140829270()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140829270)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140829270(Component_140829270* pReference)
        : pfnVtable((AnyVtable_140829270)&sub_0000000140859830), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140829270 : BasicAny_140829270
{
    void (*pVtable)();              // 0x18
    const Descriptor_140818490* pNode;      // 0x20

    __forceinline MetaAny_140829270() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140829270(Component_140829270* pReference)
        : BasicAny_140829270(pReference), pVtable(&sub_0000000140063C80), pNode(sub_0000000140818490())
    {
    }
    __forceinline MetaAny_140829270(MetaAny_140829270&& other) : MetaAny_140829270()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_140829270(pVtable, other.pVtable);
        Swap_140829270(pNode, other.pNode);
    }
    __forceinline MetaAny_140829270& operator=(MetaAny_140829270&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_140829270(other.pVtable, pVtable);
        Swap_140829270(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140829270()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_140829270 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_140829270& tReference) { tAny = MetaAny_140829270(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {}  };
struct Value_14067F590 { const void* pValue;  };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

// EnTT emplace: adds an empty string for nEntity, tells the delegates and returns the new string.
inline Inner_14025D300* Pool_140849150::Emplace(Registry_140829270* pRegistry, unsigned int nEntity)
{
    {
        Inner_14025D300 tNew;
        Vector_140849150* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Inner_14025D300(static_cast<Inner_14025D300&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_0000000140852740(tValues.pEnd, static_cast<Inner_14025D300&&>(tNew));
    }
    sub_00000001404CAC50(this, nEntity);
    Delegate_140849150* pDelegateEnd = pEnd;
    for (Delegate_140849150* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140829270
{
    Pool_140849150& Assure();   // 0x0000000140849150
    Component_140829270& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140829270
Component_140829270& sub_0000000140829270(Registry_140829270& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_140829270& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
