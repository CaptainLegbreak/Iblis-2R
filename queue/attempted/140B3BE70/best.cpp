// iblis: eh:a
#include "D2R/Allocator.h"

struct Allocator_140B3BE70
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Free(void* pMemory);
};

struct Member_140B3DC00;
void sub_0000000140B1B2C0(Member_140B3DC00* pMember);   // 0x0000000140B1B2C0

struct Member_140B3BE70
{
    void* unk0x00;                          // 0x00
    void** pData;                           // 0x08
    unsigned int nCount;                    // 0x10

    __forceinline ~Member_140B3BE70() { sub_0000000140B1B2C0((Member_140B3DC00*)this); }
};
struct Block_140B3BE70
{
    Allocator_140B3BE70* pAllocator;        // 0x00
    void* pMemory;                          // 0x08
    char unk0x10[8];

    __forceinline ~Block_140B3BE70() { pAllocator->Free(pMemory); }
};

struct Base_140B3BE70
{
    virtual ~Base_140B3BE70() {}
    Allocator_140B3BE70* pAllocator;        // 0x08
    Member_140B3BE70 t010;                  // 0x10
    Member_140B3BE70 t028;                  // 0x28
    Member_140B3BE70 t040;                  // 0x40
};
struct Object_140B3BE70 : Base_140B3BE70
{
    char unk0x058[8];
    Block_140B3BE70 t060;                   // 0x60
    Member_140B3BE70 tBlocks;               // 0x78

    Object_140B3BE70();
    ~Object_140B3BE70() override { FreeBlocks(); }
    __forceinline void FreeBlocks()
    {
        void** pEnd = tBlocks.pData + tBlocks.nCount;
        for (void** p = tBlocks.pData; p != pEnd; ++p)
            pAllocator->Free(*p);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140B3BE70::Object_140B3BE70() {}

// 0x0000000140B3BE70 thunk vdtor:Object_140B3BE70
