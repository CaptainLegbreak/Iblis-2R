#include "D2R/Allocator.h"

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80

struct Allocator_140B31A40
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Free(void* pMemory);
};

struct Table_140B31A40
{
    Allocator_140B31A40* pAllocator;        // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94

    __forceinline ~Table_140B31A40()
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
struct Table_140B33910;
void sub_0000000140B33910(Table_140B33910* pTable);   // 0x0000000140B33910
void sub_0000000140B60B70(void* pMember);   // 0x0000000140B60B70

struct MemberA_140B31A40
{
    char data[0x30];

    __forceinline ~MemberA_140B31A40() { sub_0000000140B33910((Table_140B33910*)this); }
};
struct MemberB_140B31A40
{
    char data[0x10];

    __forceinline ~MemberB_140B31A40() { sub_0000000140B60B70((void*)this); }
};
struct Object_140B60170
{
    char unk0x08[0x18];

    virtual ~Object_140B60170();            // 0x0000000140B60170
};
struct Block_140B31A40
{
    Allocator_140B31A40* pAllocator;        // 0x00
    void* pMemory;                          // 0x08

    __forceinline ~Block_140B31A40() { pAllocator->Free(pMemory); }
};
struct Part_140B31A40 : Object_140B60170
{
    char unk0x050[0x30];
    Block_140B31A40 t080;                   // 0x50

    ~Part_140B31A40() override {}
};
struct Data_140B31A40
{
    Allocator_140B31A40* pAllocator;        // 0x00
    int unk0x08;
    bool volatile bReady;                   // 0x0C
    char unk0x10[0x10];
    void* p20;                              // 0x20
    char unk0x28[8];
    Part_140B31A40 t030;                    // 0x30
    char unk0x090[0x20];
    void* pB0;                              // 0xB0
    char unk0x0b8[8];
    MemberA_140B31A40 t0C0;                 // 0xC0
    MemberB_140B31A40 t0F0;                 // 0xF0

    __forceinline ~Data_140B31A40()
    {
        if (pB0)
            pAllocator->Free((char*)pB0 - 8);
        pAllocator->Free(p20);
    }
};

__forceinline void Delete_140B31A40(Allocator_140B31A40* pAllocator, Data_140B31A40* p)
{
    if (p)
    {
        p->~Data_140B31A40();
        pAllocator->Free(p);
    }
}
struct Base_140B31A40
{
    virtual ~Base_140B31A40() {}
};
struct Object_140B31A40 : Base_140B31A40
{
    Table_140B31A40 t008;                   // 0x08
    char unk0x0a0[8];
    Data_140B31A40* pData;                  // 0xA8

    Object_140B31A40();
    ~Object_140B31A40() override { 
        Data_140B31A40* pTest = *(Data_140B31A40* volatile*)&pData;
        if (pTest && pTest->bReady)
        {
            Data_140B31A40* p = *(Data_140B31A40* volatile*)&pData;
            Allocator_140B31A40* pAllocator = p->pAllocator;
            if (p)
            {
                p->~Data_140B31A40();
                pAllocator->Free(p);
            }
        }
        pData = nullptr;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140B31A40::Object_140B31A40() {}

// 0x0000000140B31A40 thunk vdtor:Object_140B31A40
