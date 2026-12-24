#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001407B0200();   // 0x00000001407B0200
void sub_00000001407AF160();   // 0x00000001407AF160
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Object_1412FE470;
void sub_00000001412FE470(Object_1412FE470* pThis);   // 0x00000001412FE470

struct MemberA_14131E0B0
{
    char data[0x120];

    __forceinline ~MemberA_14131E0B0() { sub_00000001412FE470((Object_1412FE470*)this); }
};
struct MemberB_14131E0B0
{
    char data[0x20];

    __forceinline ~MemberB_14131E0B0() { Member_14006EFD0((D2BucketTable*)this); }
};
struct MemberC_14131E0B0
{
    char data[0x10];

    __forceinline ~MemberC_14131E0B0() { sub_0000000141298C60((Owner_0000000141298C60*)((void*)this)); }
};
struct Vector_14131E0B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[8];                        // 0x18

    __forceinline ~Vector_14131E0B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct __declspec(novtable) SecondBase_14131E0B0
{
    virtual ~SecondBase_14131E0B0() {}
};
struct Base_14131E0B0
{
    virtual ~Base_14131E0B0() {}
};
struct Object_14131E0B0 : Base_14131E0B0, SecondBase_14131E0B0
{
    MemberA_14131E0B0 t010;                 // 0x010
    MemberB_14131E0B0 t130;                 // 0x130
    Vector_14131E0B0 t150;                  // 0x150
    MemberC_14131E0B0 t170;                 // 0x170
    MemberC_14131E0B0 t180;                 // 0x180
    MemberC_14131E0B0 t190;                 // 0x190

    Object_14131E0B0();
    ~Object_14131E0B0() override { sub_00000001407B0200(); sub_00000001407AF160(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14131E0B0::Object_14131E0B0() {}

// 0x000000014131E0B0 thunk vdtor:Object_14131E0B0
