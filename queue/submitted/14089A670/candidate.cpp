// 0x000000014089A670  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

// A string with a 155-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1402A5050
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0xA0];                 // 0x18

    Inner_1402A5050()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000009aull;
        aBuffer[0] = 0;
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

struct Vector_1408BA650
{
    Inner_1402A5050* pBegin;
    Inner_1402A5050* pEnd;
    Inner_1402A5050* pCapacity;

    Inner_1402A5050* sub_00000001408C3C40(Inner_1402A5050* pWhere, Inner_1402A5050&& tValue);   // 0x00000001408C3C40

    Inner_1402A5050& Unused(Inner_1402A5050&& tValue)
    {
        new (pEnd) Inner_1402A5050(static_cast<Inner_1402A5050&&>(tValue));
        Inner_1402A5050& tResult = *pEnd;
        ++pEnd;
        return tResult;
    }
    Inner_1402A5050& EmplaceBack(Inner_1402A5050&& tValue)
    {
        Inner_1402A5050* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Inner_1402A5050(static_cast<Inner_1402A5050&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *sub_00000001408C3C40(pWhere, static_cast<Inner_1402A5050&&>(tValue));
    }
};

struct Registry_14089A670;
struct Delegate_1408BA650
{
    void (*pFn)(void* pInstance, Registry_14089A670* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of strings: a paged sparse set of entities with one string per entity, and the delegates told when one
// is added.
struct Pool_1408BA650
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1408BA650 tValues;           // 0x38
    Delegate_1408BA650* pBegin;         // 0x50
    Delegate_1408BA650* pEnd;           // 0x58

    Inner_1402A5050* Emplace(Registry_14089A670* pRegistry, unsigned int nEntity);
    void Publish(Registry_14089A670& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_1408BA650 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_14089A670& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_1408BA650 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Inner_1402A5050& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Inner_1402A5050& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_1408BA650* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Inner_1402A5050 Component_14089A670;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_14089A670;
struct Descriptor_140889830
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14089A670
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14089A670)(int nOp, const MetaAny_14089A670* pAny, void* pOther);
struct Storage_1408CAD30;
void* sub_00000001408CAD30(int nOp, Storage_1408CAD30* pStorage, void* pOther);   // 0x00000001408CAD30
struct Descriptor_140889830;
Descriptor_140889830* sub_0000000140889830();   // 0x0000000140889830

template <class T>
inline void Swap_14089A670(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14089A670
{
    AnyVtable_14089A670 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14089A670()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14089A670)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14089A670(Component_14089A670* pReference)
        : pfnVtable((AnyVtable_14089A670)&sub_00000001408CAD30), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14089A670 : BasicAny_14089A670
{
    void (*pVtable)();              // 0x18
    const Descriptor_140889830* pNode;      // 0x20

    __forceinline MetaAny_14089A670() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14089A670(Component_14089A670* pReference)
        : BasicAny_14089A670(pReference), pVtable(&sub_000000014005F410), pNode(sub_0000000140889830())
    {
    }
    __forceinline MetaAny_14089A670(MetaAny_14089A670&& other) : MetaAny_14089A670()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_14089A670(pVtable, other.pVtable);
        Swap_14089A670(pNode, other.pNode);
    }
    __forceinline MetaAny_14089A670& operator=(MetaAny_14089A670&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_14089A670(other.pVtable, pVtable);
        Swap_14089A670(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14089A670()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_14089A670 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_14089A670& tReference) { tAny = MetaAny_14089A670(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty string for nEntity, tells the delegates and returns the new string.
inline Inner_1402A5050* Pool_1408BA650::Emplace(Registry_14089A670* pRegistry, unsigned int nEntity)
{
    {
        Inner_1402A5050 tNew;
        Vector_1408BA650* v = &tValues;
        if (v->pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Inner_1402A5050(static_cast<Inner_1402A5050&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001408C3C40(tValues.pEnd, static_cast<Inner_1402A5050&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_1408BA650* pDelegateEnd = pEnd;
    for (Delegate_1408BA650* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_14089A670
{
    Pool_1408BA650& Assure();   // 0x00000001408BA650
    Component_14089A670& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x000000014089A670
Component_14089A670& sub_000000014089A670(Registry_14089A670& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_14089A670& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
