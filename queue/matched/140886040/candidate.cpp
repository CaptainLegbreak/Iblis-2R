#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_140886040
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];

    __forceinline ~String_140886040()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Entry_140886F30
{
    char data[0x60];
};
void sub_0000000140886F30(Entry_140886F30* pFirst, Entry_140886F30* pLast);   // 0x0000000140886F30

struct Vector_140886040
{
    Entry_140886F30* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_140886040()
    {
        sub_0000000140886F30(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            Entry_140886F30* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_140886040
{
    String_140886040 tName;                 // 0x08
    char unk0x030[0xA0];
    Vector_140886040 tEntries;              // 0xD0

    Object_140886040();
    virtual void sub_0000000140886030();   // 0x0000000140886030
    virtual ~Object_140886040() { sub_0000000140886920(); }
    void sub_0000000140886920();            // 0x0000000140886920
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140886040::Object_140886040() {}

// 0x0000000140886040 thunk vdtor:Object_140886040
