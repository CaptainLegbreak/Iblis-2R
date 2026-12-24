#include "D2R/Allocator.h"

struct sub_0000000140B4D810_Object;
void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0

struct Allocator_140AB7A80
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Free(void* pMemory);
};

struct Table_140AB7A80
{
    Allocator_140AB7A80* pAllocator;        // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94

    __forceinline ~Table_140AB7A80()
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
struct Table_140AB9950;
void sub_0000000140AB9950(Table_140AB9950* pTable);   // 0x0000000140AB9950
void sub_0000000140AE6C10(void* pMember);   // 0x0000000140AE6C10

struct MemberA_140AB7A80
{
    char data[0x30];

    __forceinline ~MemberA_140AB7A80() { sub_0000000140AB9950((Table_140AB9950*)this); }
};
struct MemberB_140AB7A80
{
    char data[0x10];

    __forceinline ~MemberB_140AB7A80() { sub_0000000140AE6C10((void*)this); }
};
struct Object_140AE6210
{
    char unk0x08[0x18];

    virtual ~Object_140AE6210();            // 0x0000000140AE6210
};
struct Block_140AB7A80
{
    Allocator_140AB7A80* pAllocator;        // 0x00
    void* pMemory;                          // 0x08

    __forceinline ~Block_140AB7A80() { pAllocator->Free(pMemory); }
};
struct Part_140AB7A80 : Object_140AE6210
{
    char unk0x050[0x30];
    Block_140AB7A80 t080;                   // 0x50

    ~Part_140AB7A80() override {}
};
struct Data_140AB7A80
{
    Allocator_140AB7A80* pAllocator;        // 0x00
    int unk0x08;
    bool volatile bReady;                   // 0x0C
    char unk0x10[0x10];
    void* p20;                              // 0x20
    char unk0x28[8];
    Part_140AB7A80 t030;                    // 0x30
    char unk0x090[0x20];
    void* pB0;                              // 0xB0
    char unk0x0b8[8];
    MemberA_140AB7A80 t0C0;                 // 0xC0
    MemberB_140AB7A80 t0F0;                 // 0xF0

    __forceinline ~Data_140AB7A80()
    {
        if (pB0)
            pAllocator->Free((char*)pB0 - 8);
        pAllocator->Free(p20);
    }
};

__forceinline void Delete_140AB7A80(Allocator_140AB7A80* pAllocator, Data_140AB7A80* p)
{
    if (p)
    {
        p->~Data_140AB7A80();
        pAllocator->Free(p);
    }
}
struct Base_140AB7A80
{
    virtual ~Base_140AB7A80() {}
};
struct Object_140AB7A80 : Base_140AB7A80
{
    Table_140AB7A80 t008;                   // 0x08
    char unk0x0a0[8];
    Data_140AB7A80* pData;                  // 0xA8

    Object_140AB7A80();
    ~Object_140AB7A80() override { 
        Data_140AB7A80* pTest = *(Data_140AB7A80* volatile*)&pData;
        if (pTest && pTest->bReady)
        {
            Data_140AB7A80* p = *(Data_140AB7A80* volatile*)&pData;
            Allocator_140AB7A80* pAllocator = p->pAllocator;
            if (p)
            {
                p->~Data_140AB7A80();
                pAllocator->Free(p);
            }
        }
        pData = nullptr;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140AB7A80::Object_140AB7A80() {}

// 0x0000000140AB7A80 thunk vdtor:Object_140AB7A80
