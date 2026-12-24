#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1408DD570
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1408DD570()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_1408DD570
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1408DD570()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Handle_14090BB60;
void sub_000000014090BB60(Handle_14090BB60* pHandle);   // 0x000000014090BB60
void Release(void* pObject);   // 0x00000001408869A0
// iblis: differs the object is its argument

struct Handle_1408DD570
{
    char data[0x10];

    __forceinline ~Handle_1408DD570() { sub_000000014090BB60((Handle_14090BB60*)this); }
};
struct Object_1408DD570
{
    String_1408DD570 tName;                 // 0x008
    char unk0x030[0xA0];
    Handle_1408DD570 tHandle;               // 0x0D0
    Vector_1408DD570 tItems;                // 0x0E0
    char unk0x0f8[8];
    void* pOwned;                           // 0x100

    Object_1408DD570();
    virtual void Vf0();   // 0x00000001408DD560
    virtual ~Object_1408DD570() { Clear(); }
    __forceinline void Clear()
    {
        tItems.nSize = 0;
        sub_000000014090BB60((Handle_14090BB60*)&tHandle);
        if (pOwned)
            Release(pOwned);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1408DD570::Object_1408DD570() {}

// 0x00000001408DD570 thunk vdtor:Object_1408DD570
