#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_14094EEA0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_14094EEA0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_14094EEA0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_14094EEA0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Handle_14097E700;
void sub_000000014097E700(Handle_14097E700* pHandle);   // 0x000000014097E700
void sub_00000001408F7D90(void* pObject);   // 0x00000001408F7D90
// iblis: differs the object is its argument

struct Handle_14094EEA0
{
    char data[0x10];

    __forceinline ~Handle_14094EEA0() { sub_000000014097E700((Handle_14097E700*)this); }
};
struct Object_14094EEA0
{
    String_14094EEA0 tName;                 // 0x008
    char unk0x030[0xA0];
    Handle_14094EEA0 tHandle;               // 0x0D0
    Vector_14094EEA0 tItems;                // 0x0E0
    char unk0x0f8[8];
    void* pOwned;                           // 0x100

    Object_14094EEA0();
    virtual void Vf0();   // 0x000000014094EE90
    virtual ~Object_14094EEA0() { Clear(); }
    __forceinline void Clear()
    {
        tItems.nSize = 0;
        sub_000000014097E700((Handle_14097E700*)&tHandle);
        if (pOwned)
            sub_00000001408F7D90(pOwned);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14094EEA0::Object_14094EEA0() {}

// 0x000000014094EEA0 thunk vdtor:Object_14094EEA0
