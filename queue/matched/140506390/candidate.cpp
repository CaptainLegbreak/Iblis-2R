extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// An optional byte: its value and whether it is set.
struct OptionalByte_140506390
{
    unsigned char value;
    bool engaged;

    OptionalByte_140506390(const OptionalByte_140506390& other)
    {
        engaged = other.engaged;
        if (engaged)
            value = other.value;
    }
    ~OptionalByte_140506390() { engaged = false; }
};

class RefCount_140506390
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                // 0x08
    long volatile nWeaks;               // 0x0C
};
struct WeakRef_140506390
{
    void* pObject;                      // 0x00
    RefCount_140506390* pRef;           // 0x08

    __forceinline WeakRef_140506390(WeakRef_140506390&& other) : pObject(other.pObject), pRef(other.pRef) { other.pRef = nullptr; }
    __forceinline ~WeakRef_140506390()
    {
        RefCount_140506390* p = pRef;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Object_14050E0D0
{
    int n00;                            // 0x00
    Inner_1404B0A80 first;              // 0x08
    int n60;                            // 0x60
    Inner_1404B0A80 second;             // 0x68
    unsigned char kind;                 // 0xC0
    OptionalByte_140506390 value;       // 0xC1
    WeakRef_140506390 owner;            // 0xC8

    Object_14050E0D0(Object_14050E0D0&& other)
        : n00(other.n00), first(static_cast<Inner_1404B0A80&&>(other.first)), n60(other.n60),
          second(static_cast<Inner_1404B0A80&&>(other.second)), kind(other.kind), value(other.value),
          owner(static_cast<WeakRef_140506390&&>(other.owner))
    {
    }
};
Object_14050E0D0* sub_000000014050E0D0(Object_14050E0D0* self, Object_14050E0D0* other);   // 0x000000014050E0D0

struct Owner_140506390
{
    char pad00[0x38];
    Object_14050E0D0* pBegin;           // 0x38

    void sub_0000000140506390(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries through a temporary.
// 0x0000000140506390
void Owner_140506390::sub_0000000140506390(unsigned long long nFirst, unsigned long long nSecond)
{
    Object_14050E0D0* pFirst = pBegin + nFirst;
    Object_14050E0D0* pSecond = pBegin + nSecond;
    Object_14050E0D0 tTemp(static_cast<Object_14050E0D0&&>(*pFirst));
    sub_000000014050E0D0(pFirst, pSecond);
    sub_000000014050E0D0(pSecond, &tTemp);
}
