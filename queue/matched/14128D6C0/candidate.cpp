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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_14128D6C0
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_14128D6C0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_14128D6C0()
    {
        Held_14128D6C0* pHeld = tTagged.bHeap ? (Held_14128D6C0*)(tTagged.nValue & ~1ull) : (Held_14128D6C0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14128D6C0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14128D6C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

class RefCount_14128D6C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// A shared reference: the object and its control block.
struct SharedRef_14128D6C0
{
    void* pObject;                    // 0x00
    RefCount_14128D6C0* pRefCount;    // 0x08

    ~SharedRef_14128D6C0()
    {
        RefCount_14128D6C0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Owner_14128D6C0
{
    Buffer_14128D6C0 tBuffer00;    // 0x00
    char aPad18[0x10];
    Slot_14128D6C0 tSlot28;        // 0x28
    SharedRef_14128D6C0 tRef50;    // 0x50

    ~Owner_14128D6C0();
};

// Destroys the members in reverse order: the shared reference, the tagged slot, then the buffer.
// 0x000000014128D6C0
Owner_14128D6C0::~Owner_14128D6C0()
{
}
