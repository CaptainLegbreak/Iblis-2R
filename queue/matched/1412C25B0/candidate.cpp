#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1412C25B0
{
    virtual ~RefCount_1412C25B0();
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
struct WeakPtr_1412C25B0
{
    void* pObject;                          // 0x00
    RefCount_1412C25B0* pCount;                     // 0x08

    __forceinline ~WeakPtr_1412C25B0()
    {
        RefCount_1412C25B0* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_1412C25B0
{
    void* pObject;                          // 0x00
    RefCount_1412C25B0* pCount;                     // 0x08

    __forceinline ~SharedPtr_1412C25B0() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1412C25B0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1412C25B0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void sub_00000001412BD990(void* pThis);   // 0x00000001412BD990
// iblis: differs called with the member alone
void sub_00000001412BD890(void* pThis);   // 0x00000001412BD890

struct Member_1412C25B0
{
    char data[0x10];

    __forceinline ~Member_1412C25B0() { sub_00000001412BD890(this); }
};

struct Base_1412C25B0
{
    virtual void Vf0() = 0;
    virtual void Vf1() = 0;
    virtual void Vf2() = 0;
    virtual void Vf3() = 0;
    virtual void Vf4() = 0;
    virtual void Vf5() = 0;
    virtual void Vf6() = 0;
    virtual ~Base_1412C25B0() {}
};
struct Object_1412C25B0 : Base_1412C25B0
{
    WeakPtr_1412C25B0 t008;                 // 0x08
    char unk0x018[0x10];
    WeakPtr_1412C25B0 t028;                 // 0x28
    char unk0x038[8];
    String_1412C25B0 t040;                  // 0x40
    char unk0x068[0x10];
    String_1412C25B0 t078;                  // 0x78
    char unk0x0a0[0x20];
    Member_1412C25B0 t0C0;                  // 0xC0

    Object_1412C25B0();
    void Vf0() override;   // 0x00000001412C0710
    void Vf1() override;   // 0x00000001412C0D30
    void Vf2() override;   // 0x00000001412C07B0
    void Vf3() override;   // 0x00000001412C0760
    void Vf4() override;   // 0x00000001412BA290
    void Vf5() override;   // 0x00000001412C0750
    void Vf6() override;   // 0x0000000140BB57B0
    ~Object_1412C25B0() override { sub_00000001412BD990(&t0C0); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412C25B0::Object_1412C25B0() {}

// 0x00000001412C25B0 thunk vdtor:Object_1412C25B0
