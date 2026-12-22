// 0x000000014089C020  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000003Full;
        aBuffer[0] = 0;
    }
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_1408BAB20
{
    Inner_14051EDB0* pBegin;
    Inner_14051EDB0* pEnd;
    Inner_14051EDB0* pCapacity;

    Inner_14051EDB0* EmplaceReallocate(Inner_14051EDB0* pWhere, Inner_14051EDB0&& tValue);   // 0x00000001408C3A90

    Inner_14051EDB0& Unused(Inner_14051EDB0&& tValue)
    {
        new (pEnd) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(tValue));
        Inner_14051EDB0& tResult = *pEnd;
        ++pEnd;
        return tResult;
    }
    Inner_14051EDB0& EmplaceBack(Inner_14051EDB0&& tValue)
    {
        Inner_14051EDB0* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *EmplaceReallocate(pWhere, static_cast<Inner_14051EDB0&&>(tValue));
    }
};

struct Registry_14089C020;
struct Delegate_1408BAB20
{
    void (*pFn)(void* pInstance, Registry_14089C020* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of strings: a paged sparse set of entities with one string per entity, and the delegates told when one
// is added.
struct Pool_1408BAB20
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1408BAB20 tValues;           // 0x38
    Delegate_1408BAB20* pBegin;         // 0x50
    Delegate_1408BAB20* pEnd;           // 0x58

    Inner_14051EDB0* Emplace(Registry_14089C020* pRegistry, unsigned int nEntity);
    void Publish(Registry_14089C020& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1408BAB20 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_14089C020& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1408BAB20 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Inner_14051EDB0& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Inner_14051EDB0& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_1408BAB20* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Inner_14051EDB0 Component_14089C020;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_14089C020;
struct Descriptor_140889610
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14089C020
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14089C020)(int nOp, const MetaAny_14089C020* pAny, void* pOther);
struct Storage_1408CB1F0;
void* sub_00000001408CB1F0(int nOp, Storage_1408CB1F0* pStorage, void* pOther);   // 0x00000001408CB1F0
struct Descriptor_140889610;
Descriptor_140889610* sub_0000000140889610();   // 0x0000000140889610

template <class T>
inline void Swap_14089C020(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14089C020
{
    AnyVtable_14089C020 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14089C020()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14089C020)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14089C020(Component_14089C020* pReference)
        : pfnVtable((AnyVtable_14089C020)&sub_00000001408CB1F0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14089C020 : BasicAny_14089C020
{
    void (*pVtable)();              // 0x18
    const Descriptor_140889610* pNode;      // 0x20

    __forceinline MetaAny_14089C020() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14089C020(Component_14089C020* pReference)
        : BasicAny_14089C020(pReference), pVtable(&sub_000000014005F410), pNode(sub_0000000140889610())
    {
    }
    __forceinline MetaAny_14089C020(MetaAny_14089C020&& other) : MetaAny_14089C020()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_14089C020(pVtable, other.pVtable);
        Swap_14089C020(pNode, other.pNode);
    }
    __forceinline MetaAny_14089C020& operator=(MetaAny_14089C020&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_14089C020(other.pVtable, pVtable);
        Swap_14089C020(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14089C020()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_14089C020 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_14089C020& tReference) { tAny = MetaAny_14089C020(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty string for nEntity, tells the delegates and returns the new string.
inline Inner_14051EDB0* Pool_1408BAB20::Emplace(Registry_14089C020* pRegistry, unsigned int nEntity)
{
    {
        Inner_14051EDB0 tNew;
        Vector_1408BAB20* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(tNew));
            ++v->pEnd;
        }
        else
            v->EmplaceReallocate(tValues.pEnd, static_cast<Inner_14051EDB0&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_1408BAB20* pDelegateEnd = pEnd;
    for (Delegate_1408BAB20* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_14089C020
{
    Pool_1408BAB20& Assure();   // 0x00000001408BAB20
      Component_14089C020& Emplace(  unsigned int   nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x000000014089C020
Component_14089C020& sub_000000014089C020(Registry_14089C020& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_14089C020& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
