extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Element_140597540;
void sub_0000000140597540(Element_140597540* pFirst, Element_140597540* pLast);   // 0x0000000140597540

// A small vector of 0xC0-byte elements whose buffer is on the heap while the capacity word is not negative.
struct Vector_14057D6D0
{
    Element_140597540* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    void Assign(Vector_14057D6D0* pOther);   // 0x000000014057F230
};

// A weak reference whose move leaves the source's object pointer in place.
struct WeakPtr_14057D6D0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline WeakPtr_14057D6D0& operator=(WeakPtr_14057D6D0&& tOther)
    {
        RefCount_0000000140847080* pNewRef = tOther.pRefCount;
        void* pNewObject = tOther.pObject;
        tOther.pRefCount = nullptr;
        RefCount_0000000140847080* pOldRef = pRefCount;
        pObject = pNewObject;
        pRefCount = pNewRef;
        if (pOldRef && _InterlockedExchangeAdd(&pOldRef->nWeaks, -1) == 1)
            pOldRef->DeleteThis();
        return *this;
    }
};

struct Object_14057D6D0
{
    Vector_14057D6D0 tElements;             // 0x000
    char unk0x018[0x318 - 0x18];
    WeakPtr_14057D6D0 tOwner;               // 0x318
};

// Move assignment: destroys and frees the elements, takes the other's elements, then its weak reference.
// 0x000000014057D6D0
Object_14057D6D0* sub_000000014057D6D0(Object_14057D6D0* pThis, Object_14057D6D0* pOther)
{
    if (pThis != pOther)
    {
        Vector_14057D6D0& tElements = pThis->tElements;
        sub_0000000140597540(tElements.pData, (Element_140597540*)((char*)tElements.pData + tElements.nSize * 0xC0));
        if (tElements.nCapacity >= 0)
        {
            void* pOld = tElements.pData;
            sub_0000000140BB4BD0()->Free(pOld);
            tElements.pData = nullptr;
        }
        tElements.Assign(&pOther->tElements);
    }
    pThis->tOwner = static_cast<WeakPtr_14057D6D0&&>(pOther->tOwner);
    return pThis;
}
