// A compiler-made scalar deleting destructor with an inline destructor: two strings freed through the shared
// allocator, a member with its own destructor, an owned polymorphic object, then the base's vtable.
#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Text_14143BC60
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, negative while pData is the local buffer
    char aBuffer[16];               // 0x18

    Text_14143BC60();
    ~Text_14143BC60()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Member_14143BC60
{
    char unk00[0x50];
    Member_14143BC60();
    ~Member_14143BC60();   // 0x0000000140C99630
};

struct Owned_14143BC60
{
    virtual ~Owned_14143BC60();
};

struct OwnedPtr_14143BC60
{
    Owned_14143BC60* p;
    ~OwnedPtr_14143BC60() { delete p; }
};

struct Base_14143BC60
{
    Base_14143BC60();
    virtual ~Base_14143BC60() {}
};

struct Object_14143BC60 : Base_14143BC60
{
    OwnedPtr_14143BC60 tOwned;      // 0x08
    char unk10[8];                  // 0x10
    Member_14143BC60 tMember;       // 0x18
    Text_14143BC60 tFirst;          // 0x68
    Text_14143BC60 tSecond;         // 0x90

    Object_14143BC60();
    ~Object_14143BC60() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14143BC60::Object_14143BC60() {}

// 0x000000014143BC60 thunk vdtor:Object_14143BC60
