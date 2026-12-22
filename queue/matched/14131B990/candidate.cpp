#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_141338D30
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_14131B990
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_14131B990()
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
struct Buffer_14131B990
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
    char aInline[0x10];        // 0x18

    ~Buffer_14131B990()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A chained hash table, cleared by its destructor.
struct Map_14131B990
{
    char aData[0x20];

    ~Map_14131B990() { sub_0000000140095510((Map_140095510*)this); }
};

struct Text_14131B940 { char aData[0x28]; ~Text_14131B940(); };

struct Service_14131B990
{
    virtual void Vf0() = 0;
    virtual Text_14131B940 GetName() const;         // 0x000000014131B940
    virtual ~Service_14131B990();                   // 0x000000014131B990

    Buffer_14131B990 tString08;    // 0x008
    Buffer_14131B990 tString30;    // 0x030
    Buffer_14131B990 tString58;    // 0x058
    Buffer_14131B990 tString80;    // 0x080
    char aPadA8[0x30];
    Map_14131B990 tMapD8;          // 0x0D8
    Buffer_14131B990 tStringF8;    // 0x0F8
    char aPad120[0x8];
    Slot_14131B990 tSlot128;       // 0x128
    Slot_14131B990 tSlot150;       // 0x150
};

// Destroys the members in reverse order: two callables, the table and five strings.
// 0x000000014131B990
__declspec(noinline) Service_14131B990::~Service_14131B990()
{
}
