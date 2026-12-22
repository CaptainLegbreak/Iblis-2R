#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1413C0110
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1413C0110()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1413C0110;
extern const void* volatile g_0000000141E10620;   // 0x0000000141E10620

struct Message_1413C0110
{
    virtual ~Message_1413C0110();
};
// The unsized delete: takes the current allocator first, then checks for null.
__forceinline void Free_1413C0110(void* pMemory)
{
    GetAllocator();
    if (pMemory)
        g_pAllocator->Free(pMemory);
}
struct RepeatedField_1413C0110
{
    void* pElements;                        // 0x00
    char unk0x08[8];

    __forceinline ~RepeatedField_1413C0110() { Free_1413C0110(pElements); }
};
struct Base_1413C0110
{
    virtual ~Base_1413C0110() {}
};
struct Object_1413C0110 : Base_1413C0110
{
    String_1413C0110 tUnknownFields;        // 0x08
    char unk0x030[8];
    RepeatedField_1413C0110 t038;           // 0x38
    char unk0x048[8];
    RepeatedField_1413C0110 t050;           // 0x50
    Message_1413C0110* pMessage;            // 0x60

    Object_1413C0110();
    ~Object_1413C0110() override { SharedDtor(); }
    __forceinline void SharedDtor()
    {
        if (this == g_0000000141E10620)
            return;
        delete pMessage;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1413C0110::Object_1413C0110() {}

// 0x00000001413C0110 thunk vdtor:Object_1413C0110
