#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_1412B2280
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_1412953E0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_1412953E0()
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
struct Buffer_1412953E0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
    char aInline[0x10];        // 0x18

    ~Buffer_1412953E0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A chained hash table, cleared by its destructor.
struct Map_1412953E0
{
    char aData[0x20];

    ~Map_1412953E0() { sub_0000000140084B00((Map_140084B00*)this); }
};

struct Text_141295390 { char aData[0x28]; ~Text_141295390(); };

struct Service_1412953E0
{
    virtual void Vf0() = 0;
    virtual Text_141295390 GetName() const;         // 0x0000000141295390
    virtual ~Service_1412953E0();                   // 0x00000001412953E0

    Buffer_1412953E0 tString08;    // 0x008
    Buffer_1412953E0 tString30;    // 0x030
    Buffer_1412953E0 tString58;    // 0x058
    Buffer_1412953E0 tString80;    // 0x080
    char aPadA8[0x30];
    Map_1412953E0 tMapD8;          // 0x0D8
    Buffer_1412953E0 tStringF8;    // 0x0F8
    char aPad120[0x8];
    Slot_1412953E0 tSlot128;       // 0x128
    Slot_1412953E0 tSlot150;       // 0x150
};

// Destroys the members in reverse order: two callables, the table and five strings.
// 0x00000001412953E0
__declspec(noinline) Service_1412953E0::~Service_1412953E0()
{
}
