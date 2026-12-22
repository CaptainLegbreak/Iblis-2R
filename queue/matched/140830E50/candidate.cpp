// 0x0000000140830E50  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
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
class RefCount_140830E50
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* Slot0() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct SharedRef_140830E50
{
    void* pObject;                          // 0x00
    RefCount_140830E50* pRefCount;                  // 0x08

    SharedRef_140830E50() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_140830E50(SharedRef_140830E50&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount) { tOther.pObject = nullptr; tOther.pRefCount = nullptr; }
    ~SharedRef_140830E50()
    {
        RefCount_140830E50* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
struct Component_140830E50_
{
    Inner_1402A5050 sName;                  // 0x00
    SharedRef_140830E50 tRef;                       // 0xB8
};

struct Vector_14053C750
{
    Component_140830E50_* pBegin;
    Component_140830E50_* pEnd;
    Component_140830E50_* pCapacity;

    Component_140830E50_* sub_0000000140839630(Component_140830E50_* pWhere, Component_140830E50_&& tValue);   // 0x0000000140839630
};

struct Registry_140830E50;
struct Delegate_14053C750
{
    void (*pFn)(void* pInstance, Registry_140830E50* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of the components: a paged sparse set of entities with one component per entity, and the delegates told when one
// is added.
struct Pool_14053C750
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14053C750 tValues;           // 0x38
    Delegate_14053C750* pBegin;         // 0x50
    Delegate_14053C750* pEnd;           // 0x58

    Component_140830E50_* Emplace(Registry_140830E50* pRegistry, unsigned int nEntity);
    void Publish(Registry_140830E50& tRegistry, unsigned int nEntity) const
    {
        for (const Delegate_14053C750 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    void PublishRef(Registry_140830E50& tRegistry, const unsigned int& nEntity) const
    {
        for (const Delegate_14053C750 *p = pBegin, *e = pEnd; p != e; ++p)
            p->pFn(p->pInstance, &tRegistry, nEntity);
    }
    unsigned long long Index(unsigned int n) const { return ppPages[(n >> 8) & 0xFFF][n & 0xFF]; }
    Component_140830E50_& Get(unsigned int n) { return tValues.pBegin[Index(n)]; }
    const Component_140830E50_& GetC(unsigned int n) const { return tValues.pBegin[Index(n)]; }
};

void sub_00000001405394F0(Pool_14053C750* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

typedef Component_140830E50_ Component_140830E50;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140830E50;
struct Descriptor_14082CD50
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140830E50
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140830E50)(int nOp, const MetaAny_140830E50* pAny, void* pOther);
struct Storage_14083C580;
void* sub_000000014083C580(int nOp, Storage_14083C580* pStorage, void* pOther);   // 0x000000014083C580
struct Descriptor_14082CD50;
Descriptor_14082CD50* sub_000000014082CD50();   // 0x000000014082CD50

template <class T>
inline void Swap_140830E50(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140830E50
{
    AnyVtable_140830E50 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140830E50()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140830E50)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140830E50(Component_140830E50* pReference)
        : pfnVtable((AnyVtable_140830E50)&sub_000000014083C580), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140830E50 : BasicAny_140830E50
{
    void (*pVtable)();              // 0x18
    const Descriptor_14082CD50* pNode;      // 0x20

    __forceinline MetaAny_140830E50() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140830E50(Component_140830E50* pReference)
        : BasicAny_140830E50(pReference), pVtable(&sub_000000014005F410), pNode(sub_000000014082CD50())
    {
    }
    __forceinline MetaAny_140830E50(MetaAny_140830E50&& other) : MetaAny_140830E50()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140830E50(pVtable, other.pVtable);
        Swap_140830E50(pNode, other.pNode);
    }
    __forceinline MetaAny_140830E50& operator=(MetaAny_140830E50&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_140830E50(other.pVtable, pVtable);
        Swap_140830E50(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140830E50()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_140830E50 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_140830E50& tReference) { tAny = MetaAny_140830E50(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {}  };
struct Value_1406EF1C0 { const void* pValue;  };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the new component.
inline Component_140830E50_* Pool_14053C750::Emplace(Registry_140830E50* pRegistry, unsigned int nEntity)
{
    {
        Component_140830E50_&& tNew = Component_140830E50_{};
        Vector_14053C750* v = &tValues;
        if (tValues.pEnd != tValues.pCapacity)
        {
            ::new ((void*)tValues.pEnd) Component_140830E50_(static_cast<Component_140830E50_&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_0000000140839630(tValues.pEnd, static_cast<Component_140830E50_&&>(tNew));
    }
    sub_00000001405394F0(this, nEntity);
    Delegate_14053C750* pDelegateEnd = pEnd;
    for (Delegate_14053C750* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

struct Registry_140830E50
{
    Pool_14053C750& Assure();   // 0x000000014053C750
    Component_140830E50& Emplace(unsigned int nEntity) { return *Assure().Emplace(this, nEntity); }
};

// 0x0000000140830E50
Component_140830E50& sub_0000000140830E50(Registry_140830E50& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140830E50& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
