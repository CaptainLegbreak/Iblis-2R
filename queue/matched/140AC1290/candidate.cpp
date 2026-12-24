#include "D2R/Allocator.h"

struct sub_0000000140B4D810_Object;
void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0

struct Allocator_140AC1290
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Free(void* pMemory);
};

struct Table_140AC1290
{
    Allocator_140AC1290* pAllocator;        // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94

    __forceinline ~Table_140AC1290()
    {
        n94 = 0;
        sub_0000000140B4D8E0((sub_0000000140B4D810_Object*)this);
        if (pData)
        {
            pAllocator->Free(pData);
            pData = nullptr;
        }
        n84 = 0;
    }
};
struct Handle_140AC1290
{
    union
    {
        unsigned long long nTagged;         // 0x00: the allocator; bit 0 is set when nothing is owned
        unsigned char bNotOwned : 1;
    };
    void* pMemory;                          // 0x08

    __forceinline ~Handle_140AC1290()
    {
        if (!bNotOwned)
            ((Allocator_140AC1290*)(nTagged & ~1ull))->Free(pMemory);
    }
};
struct Member_140AE40B0
{
    char data[0x40];

    ~Member_140AE40B0();                    // 0x0000000140AE40B0
};

struct Base_140AC1290
{
    virtual ~Base_140AC1290() {}
};
struct Object_140AC1290 : Base_140AC1290
{
    char unk0x008[8];
    Table_140AC1290 t010;                   // 0x010
    char unk0x0a8[8];
    Handle_140AC1290 t0B0;                  // 0x0B0
    char unk0x0c0[0x10];
    Member_140AE40B0 t0D0;                  // 0x0D0

    Object_140AC1290();
    ~Object_140AC1290() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140AC1290::Object_140AC1290() {}

// 0x0000000140AC1290 thunk vdtor:Object_140AC1290
