// iblis: eh:a
#include "D2R/Allocator.h"

struct Allocator_140AC1EB0
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Free(void* pMemory);
};

struct Member_140AC3C40;
void sub_0000000140AA13F0(Member_140AC3C40* pMember);   // 0x0000000140AA13F0

struct Member_140AC1EB0
{
    void* unk0x00;                          // 0x00
    void** pData;                           // 0x08
    unsigned int nCount;                    // 0x10

    __forceinline ~Member_140AC1EB0() { sub_0000000140AA13F0((Member_140AC3C40*)this); }
};
struct Block_140AC1EB0
{
    Allocator_140AC1EB0* pAllocator;        // 0x00
    void* pMemory;                          // 0x08
    char unk0x10[8];

    __forceinline ~Block_140AC1EB0() { pAllocator->Free(pMemory); }
};

struct Base_140AC1EB0
{
    virtual ~Base_140AC1EB0() {}
    Allocator_140AC1EB0* pAllocator;        // 0x08
    Member_140AC1EB0 t010;                  // 0x10
    Member_140AC1EB0 t028;                  // 0x28
    Member_140AC1EB0 t040;                  // 0x40
};
struct Object_140AC1EB0 : Base_140AC1EB0
{
    char unk0x058[8];
    Block_140AC1EB0 t060;                   // 0x60
    Member_140AC1EB0 tBlocks;               // 0x78

    Object_140AC1EB0();
    ~Object_140AC1EB0() override { FreeBlocks(); }
    __forceinline void FreeBlocks()
    {
        void** pEnd = tBlocks.pData + tBlocks.nCount;
        for (void** p = tBlocks.pData; p != pEnd; ++p)
            pAllocator->Free(*p);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140AC1EB0::Object_140AC1EB0() {}

// 0x0000000140AC1EB0 thunk vdtor:Object_140AC1EB0
