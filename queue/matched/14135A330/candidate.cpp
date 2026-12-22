#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_14135A330
{
    virtual ~RefCount_14135A330();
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
struct SharedPtr_14135A330
{
    void* pObject;                          // 0x00
    RefCount_14135A330* pCount;                     // 0x08

    __forceinline ~SharedPtr_14135A330() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_14135A330
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_14135A330()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_14135A330
{
    char unk0x000[8];
    SharedPtr_14135A330 tShared;            // 0x08
    char unk0x018[8];
    String_14135A330 t020;                  // 0x20
    String_14135A330 t048;                  // 0x48
    String_14135A330 t070;                  // 0x70

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_14135A330(Object_14135A330* pObject)
{
    delete pObject;
}

// 0x000000014135A330 thunk vdtor:Object_14135A330
