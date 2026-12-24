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
struct Held_1412B2280
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_1412B2280
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_1412B2280()
    {
        Held_1412B2280* pHeld = tTagged.bHeap ? (Held_1412B2280*)(tTagged.nValue & ~1ull) : (Held_1412B2280*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1412B2280
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1412B2280()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00

// A chained hash table, cleared by its destructor.
struct Map_1412B2280
{
    unsigned long long nBuckets;   // 0x00
    void** ppBuckets;              // 0x08
    char aPad10[0x10];

    ~Map_1412B2280() { sub_0000000140084B00((Map_140084B00*)this); }
};

class RefCount_1412B2280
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
struct SharedRef_1412B2280
{
    void* pObject;                    // 0x00
    RefCount_1412B2280* pRefCount;    // 0x08

    ~SharedRef_1412B2280()
    {
        RefCount_1412B2280* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Owner_1412B2280
{
    Slot_1412B2280 tSlot00;        // 0x00
    Slot_1412B2280 tSlot28;        // 0x28
    Slot_1412B2280 tSlot50;        // 0x50
    Slot_1412B2280 tSlot78;        // 0x78
    Buffer_1412B2280 tBufferA0;    // 0xA0
    char aPadB8[0x10];
    Map_1412B2280 tMapC8;          // 0xC8
    SharedRef_1412B2280 tRefE8;    // 0xE8
    Map_1412B2280 tMapF8;          // 0xF8
    char aPad118[0x8];
    Buffer_1412B2280 tBuffer120;   // 0x120
    char aPad138[0x10];
    Buffer_1412B2280 tBuffer148;   // 0x148
    char aPad160[0x10];
    Buffer_1412B2280 tBuffer170;   // 0x170
    char aPad188[0x1C];
    bool bFlag1A4;                 // 0x1A4
    char aPad1A5[7];
    bool bFlag1AC;                 // 0x1AC

    ~Owner_1412B2280();
};

// Clears both flags, then destroys the members in reverse order.
// 0x00000001412B2280
Owner_1412B2280::~Owner_1412B2280()
{
    bFlag1AC = false;
    bFlag1A4 = false;
}
