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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_141338D30
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_141338D30
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_141338D30()
    {
        Held_141338D30* pHeld = tTagged.bHeap ? (Held_141338D30*)(tTagged.nValue & ~1ull) : (Held_141338D30*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_141338D30
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_141338D30()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510

// A chained hash table, cleared by its destructor.
struct Map_141338D30
{
    unsigned long long nBuckets;   // 0x00
    void** ppBuckets;              // 0x08
    char aPad10[0x10];

    ~Map_141338D30() { sub_0000000140095510((Map_140095510*)this); }
};

class RefCount_141338D30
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
struct SharedRef_141338D30
{
    void* pObject;                    // 0x00
    RefCount_141338D30* pRefCount;    // 0x08

    ~SharedRef_141338D30()
    {
        RefCount_141338D30* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Owner_141338D30
{
    Slot_141338D30 tSlot00;        // 0x00
    Slot_141338D30 tSlot28;        // 0x28
    Slot_141338D30 tSlot50;        // 0x50
    Slot_141338D30 tSlot78;        // 0x78
    Buffer_141338D30 tBufferA0;    // 0xA0
    char aPadB8[0x10];
    Map_141338D30 tMapC8;          // 0xC8
    SharedRef_141338D30 tRefE8;    // 0xE8
    Map_141338D30 tMapF8;          // 0xF8
    char aPad118[0x8];
    Buffer_141338D30 tBuffer120;   // 0x120
    char aPad138[0x10];
    Buffer_141338D30 tBuffer148;   // 0x148
    char aPad160[0x10];
    Buffer_141338D30 tBuffer170;   // 0x170
    char aPad188[0x1C];
    bool bFlag1A4;                 // 0x1A4
    char aPad1A5[7];
    bool bFlag1AC;                 // 0x1AC

    ~Owner_141338D30();
};

// Clears both flags, then destroys the members in reverse order.
// 0x0000000141338D30
Owner_141338D30::~Owner_141338D30()
{
    bFlag1AC = false;
    bFlag1A4 = false;
}
