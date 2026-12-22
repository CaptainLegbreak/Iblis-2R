#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141349390
{
    virtual ~RefCount_141349390();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                Delete();
        }
    }
};
struct WeakPtr_141349390
{
    void* pObject;                          // 0x00
    RefCount_141349390* pCount;                     // 0x08

    __forceinline ~WeakPtr_141349390()
    {
        RefCount_141349390* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_141349390
{
    void* pObject;                          // 0x00
    RefCount_141349390* pCount;                     // 0x08

    __forceinline ~SharedPtr_141349390() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141349390
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141349390()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_0000000141344480(void* pThis);   // 0x0000000141344480
// iblis: differs called with the member alone
void sub_0000000141344340(void* pThis);   // 0x0000000141344340

struct Member_141349390
{
    char data[0x10];

    __forceinline ~Member_141349390() { sub_0000000141344340(this); }
};

struct Base_141349390
{
    virtual void Vf0() = 0;
    virtual void Vf1() = 0;
    virtual void Vf2() = 0;
    virtual void Vf3() = 0;
    virtual void Vf4() = 0;
    virtual void Vf5() = 0;
    virtual void Vf6() = 0;
    virtual ~Base_141349390() {}
};
struct Object_141349390 : Base_141349390
{
    WeakPtr_141349390 t008;                 // 0x08
    char unk0x018[0x10];
    WeakPtr_141349390 t028;                 // 0x28
    char unk0x038[8];
    String_141349390 t040;                  // 0x40
    char unk0x068[0x10];
    String_141349390 t078;                  // 0x78
    char unk0x0a0[0x20];
    Member_141349390 t0C0;                  // 0xC0

    Object_141349390();
    void Vf0() override;   // 0x0000000141347400
    void Vf1() override;   // 0x0000000141347A20
    void Vf2() override;   // 0x00000001413474A0
    void Vf3() override;   // 0x0000000141347450
    void Vf4() override;   // 0x0000000141340D30
    void Vf5() override;   // 0x0000000141347440
    void Vf6() override;   // 0x0000000140C30710
    ~Object_141349390() override { sub_0000000141344480(&t0C0); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141349390::Object_141349390() {}

// 0x0000000141349390 thunk vdtor:Object_141349390
