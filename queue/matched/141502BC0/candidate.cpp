#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141502BC0
{
    virtual ~RefCount_141502BC0();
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
struct SharedPtr_141502BC0
{
    void* pObject;                          // 0x00
    RefCount_141502BC0* pCount;                     // 0x08

    __forceinline ~SharedPtr_141502BC0() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141502BC0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141502BC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_141502BC0
{
    char unk0x000[8];
    String_141502BC0 t008;                  // 0x08
    String_141502BC0 t030;                  // 0x30
    SharedPtr_141502BC0 t058;               // 0x58
    SharedPtr_141502BC0 t068;               // 0x68

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_141502BC0(Object_141502BC0* pObject)
{
    delete pObject;
}

// 0x0000000141502BC0 thunk vdtor:Object_141502BC0
