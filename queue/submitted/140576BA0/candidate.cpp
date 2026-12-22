// Swaps two components of an EnTT storage: a small vector and a weak reference.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_140576BA0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;            // 0x08
    long volatile nWeaks;           // 0x0C
};
struct Element_140597540
{
    char aData[0xC0];
};
void sub_0000000140597540(Element_140597540* pFirst, Element_140597540* pLast);   // 0x0000000140597540

// A small vector of four inline elements; the capacity's top bit marks storage it does not own.
struct Vector_14057D6D0
{
    Element_140597540* pData;       // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aInline[0x300];            // 0x18

    void Assign(Vector_14057D6D0* pOther);   // 0x000000014057F230
    __forceinline Vector_14057D6D0(Vector_14057D6D0&& other)
    {
        pData = reinterpret_cast<Element_140597540*>(aInline);
        nSize = 0;
        nCapacity = 0x8000000000000004;
        Assign(&other);
    }
    __forceinline ~Vector_14057D6D0()
    {
        sub_0000000140597540(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Weak_140576BA0
{
    void* pObject;                  // 0x00
    RefCount_140576BA0* pRef;       // 0x08

    __forceinline Weak_140576BA0(Weak_140576BA0&& other) : pObject(other.pObject), pRef(other.pRef) { other.pRef = 0; }
    __forceinline ~Weak_140576BA0()
    {
        RefCount_140576BA0* p = pRef;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Item_140576BA0
{
    Vector_14057D6D0 tElements;     // 0x000
    Weak_140576BA0 tOwner;          // 0x318

    __forceinline Item_140576BA0(Item_140576BA0&& other)
        : tElements(static_cast<Vector_14057D6D0&&>(other.tElements)), tOwner(static_cast<Weak_140576BA0&&>(other.tOwner))
    {
    }
};
struct Object_14057D6D0;
Object_14057D6D0* sub_000000014057D6D0(Object_14057D6D0* pThis, Object_14057D6D0* pOther);   // 0x000000014057D6D0

struct Pool_140576BA0
{
    char unk0x00[0x38];
    Item_140576BA0* pElements;                // 0x38
};

// 0x0000000140576BA0
void sub_0000000140576BA0(Pool_140576BA0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_140576BA0& tA = pPool->pElements[nIndexA];
    Item_140576BA0& tB = pPool->pElements[nIndexB];
    Item_140576BA0 tTmp(static_cast<Item_140576BA0&&>(tA));
    sub_000000014057D6D0(reinterpret_cast<Object_14057D6D0*>(&tA), reinterpret_cast<Object_14057D6D0*>(&tB));
    sub_000000014057D6D0(reinterpret_cast<Object_14057D6D0*>(&tB), reinterpret_cast<Object_14057D6D0*>(&tTmp));
}
