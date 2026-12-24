#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1412D1510
{
    virtual ~RefCount_1412D1510();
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
struct SharedPtr_1412D1510
{
    void* pObject;                          // 0x00
    RefCount_1412D1510* pCount;                     // 0x08

    __forceinline ~SharedPtr_1412D1510() { if (pCount) pCount->Release(); }
};

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1412D1510
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1412D1510()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1412D1510
{
    char unk0x000[8];
    SharedPtr_1412D1510 tShared;            // 0x08
    char unk0x018[8];
    String_1412D1510 t020;                  // 0x20
    String_1412D1510 t048;                  // 0x48
    String_1412D1510 t070;                  // 0x70

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_1412D1510(Object_1412D1510* pObject)
{
    delete pObject;
}

// 0x00000001412D1510 thunk vdtor:Object_1412D1510
