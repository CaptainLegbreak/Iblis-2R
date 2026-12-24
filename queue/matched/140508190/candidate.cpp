// Swaps two components of an EnTT storage: a small vector and a weak reference.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_140508190
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;            // 0x08
    long volatile nWeaks;           // 0x0C
};
struct Element_140528C10
{
    char aData[0xC0];
};
void sub_0000000140528C10(Element_140528C10* pFirst, Element_140528C10* pLast);   // 0x0000000140528C10

// A small vector of four inline elements; the capacity's top bit marks storage it does not own.
struct Vector_14050ECC0
{
    Element_140528C10* pData;       // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aInline[0x300];            // 0x18

    void Assign(Vector_14050ECC0* pOther);   // 0x0000000140510820
    __forceinline Vector_14050ECC0(Vector_14050ECC0&& other)
    {
        pData = reinterpret_cast<Element_140528C10*>(aInline);
        nSize = 0;
        nCapacity = 0x8000000000000004;
        Assign(&other);
    }
    __forceinline ~Vector_14050ECC0()
    {
        sub_0000000140528C10(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Weak_140508190
{
    void* pObject;                  // 0x00
    RefCount_140508190* pRef;       // 0x08

    __forceinline Weak_140508190(Weak_140508190&& other) : pObject(other.pObject), pRef(other.pRef) { other.pRef = 0; }
    __forceinline ~Weak_140508190()
    {
        RefCount_140508190* p = pRef;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Item_140508190
{
    Vector_14050ECC0 tElements;     // 0x000
    Weak_140508190 tOwner;          // 0x318

    __forceinline Item_140508190(Item_140508190&& other)
        : tElements(static_cast<Vector_14050ECC0&&>(other.tElements)), tOwner(static_cast<Weak_140508190&&>(other.tOwner))
    {
    }
};
struct Object_14050ECC0;
Object_14050ECC0* sub_000000014050ECC0(Object_14050ECC0* pThis, Object_14050ECC0* pOther);   // 0x000000014050ECC0

struct Pool_140508190
{
    char unk0x00[0x38];
    Item_140508190* pElements;                // 0x38
};

// 0x0000000140508190
void sub_0000000140508190(Pool_140508190* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_140508190& tA = pPool->pElements[nIndexA];
    Item_140508190& tB = pPool->pElements[nIndexB];
    Item_140508190 tTmp(static_cast<Item_140508190&&>(tA));
    sub_000000014050ECC0(reinterpret_cast<Object_14050ECC0*>(&tA), reinterpret_cast<Object_14050ECC0*>(&tB));
    sub_000000014050ECC0(reinterpret_cast<Object_14050ECC0*>(&tB), reinterpret_cast<Object_14050ECC0*>(&tTmp));
}
