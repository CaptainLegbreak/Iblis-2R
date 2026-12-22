#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1408F7480
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];

    __forceinline ~String_1408F7480()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Entry_1408F8320
{
    char data[0x60];
};
void sub_00000001408F8320(Entry_1408F8320* pFirst, Entry_1408F8320* pLast);   // 0x00000001408F8320

struct Vector_1408F7480
{
    Entry_1408F8320* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1408F7480()
    {
        sub_00000001408F8320(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            Entry_1408F8320* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_1408F7480
{
    String_1408F7480 tName;                 // 0x08
    char unk0x030[0xA0];
    Vector_1408F7480 tEntries;              // 0xD0

    Object_1408F7480();
    virtual void sub_00000001408F7470();   // 0x00000001408F7470
    virtual ~Object_1408F7480() { sub_00000001408F7D10(); }
    void sub_00000001408F7D10();            // 0x00000001408F7D10
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1408F7480::Object_1408F7480() {}

// 0x00000001408F7480 thunk vdtor:Object_1408F7480
