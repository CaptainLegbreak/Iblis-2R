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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// An optional byte: its value and whether it is set.
struct OptionalByte_140574DA0
{
    unsigned char value;
    bool engaged;

    OptionalByte_140574DA0(const OptionalByte_140574DA0& other)
    {
        engaged = other.engaged;
        if (engaged)
            value = other.value;
    }
    ~OptionalByte_140574DA0() { engaged = false; }
};

class RefCount_140574DA0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                // 0x08
    long volatile nWeaks;               // 0x0C
};
struct WeakRef_140574DA0
{
    void* pObject;                      // 0x00
    RefCount_140574DA0* pRef;           // 0x08

    __forceinline WeakRef_140574DA0(WeakRef_140574DA0&& other) : pObject(other.pObject), pRef(other.pRef) { other.pRef = nullptr; }
    __forceinline ~WeakRef_140574DA0()
    {
        RefCount_140574DA0* p = pRef;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Object_14057CAE0
{
    int n00;                            // 0x00
    Inner_14051EDB0 first;              // 0x08
    int n60;                            // 0x60
    Inner_14051EDB0 second;             // 0x68
    unsigned char kind;                 // 0xC0
    OptionalByte_140574DA0 value;       // 0xC1
    WeakRef_140574DA0 owner;            // 0xC8

    Object_14057CAE0(Object_14057CAE0&& other)
        : n00(other.n00), first(static_cast<Inner_14051EDB0&&>(other.first)), n60(other.n60),
          second(static_cast<Inner_14051EDB0&&>(other.second)), kind(other.kind), value(other.value),
          owner(static_cast<WeakRef_140574DA0&&>(other.owner))
    {
    }
};
Object_14057CAE0* sub_000000014057CAE0(Object_14057CAE0* self, Object_14057CAE0* other);   // 0x000000014057CAE0

struct Owner_140574DA0
{
    char pad00[0x38];
    Object_14057CAE0* pBegin;           // 0x38

    void sub_0000000140574DA0(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries through a temporary.
// 0x0000000140574DA0
void Owner_140574DA0::sub_0000000140574DA0(unsigned long long nFirst, unsigned long long nSecond)
{
    Object_14057CAE0* pFirst = pBegin + nFirst;
    Object_14057CAE0* pSecond = pBegin + nSecond;
    Object_14057CAE0 tTemp(static_cast<Object_14057CAE0&&>(*pFirst));
    sub_000000014057CAE0(pFirst, pSecond);
    sub_000000014057CAE0(pSecond, &tTemp);
}
