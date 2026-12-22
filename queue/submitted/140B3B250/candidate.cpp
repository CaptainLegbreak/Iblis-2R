#include "D2R/Allocator.h"

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80

struct Allocator_140B3B250
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Free(void* pMemory);
};

struct Table_140B3B250
{
    Allocator_140B3B250* pAllocator;        // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94

    __forceinline ~Table_140B3B250()
    {
        n94 = 0;
        sub_0000000140BC7C80((sub_0000000140BC7BB0_Object*)this);
        if (pData)
        {
            pAllocator->Free(pData);
            pData = nullptr;
        }
        n84 = 0;
    }
};
struct Handle_140B3B250
{
    union
    {
        unsigned long long nTagged;         // 0x00: the allocator; bit 0 is set when nothing is owned
        unsigned char bNotOwned : 1;
    };
    void* pMemory;                          // 0x08

    __forceinline ~Handle_140B3B250()
    {
        if (!bNotOwned)
            ((Allocator_140B3B250*)(nTagged & ~1ull))->Free(pMemory);
    }
};
struct Member_140B5E010
{
    char data[0x40];

    ~Member_140B5E010();                    // 0x0000000140B5E010
};

struct Base_140B3B250
{
    virtual ~Base_140B3B250() {}
};
struct Object_140B3B250 : Base_140B3B250
{
    char unk0x008[8];
    Table_140B3B250 t010;                   // 0x010
    char unk0x0a8[8];
    Handle_140B3B250 t0B0;                  // 0x0B0
    char unk0x0c0[0x10];
    Member_140B5E010 t0D0;                  // 0x0D0

    Object_140B3B250();
    ~Object_140B3B250() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140B3B250::Object_140B3B250() {}

// 0x0000000140B3B250 thunk vdtor:Object_140B3B250
