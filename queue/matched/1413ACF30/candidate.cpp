#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140821320();   // 0x0000000140821320
void sub_0000000140820280();   // 0x0000000140820280
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Object_14138D370;
void sub_000000014138D370(Object_14138D370* pThis);   // 0x000000014138D370

struct MemberA_1413ACF30
{
    char data[0x120];

    __forceinline ~MemberA_1413ACF30() { sub_000000014138D370((Object_14138D370*)this); }
};
struct MemberB_1413ACF30
{
    char data[0x20];

    __forceinline ~MemberB_1413ACF30() { Member_140079D20((D2BucketTable*)this); }
};
struct MemberC_1413ACF30
{
    char data[0x10];

    __forceinline ~MemberC_1413ACF30() { sub_000000014131F210((Owner_000000014131F210*)((void*)this)); }
};
struct Vector_1413ACF30
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[8];                        // 0x18

    __forceinline ~Vector_1413ACF30()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct __declspec(novtable) SecondBase_1413ACF30
{
    virtual ~SecondBase_1413ACF30() {}
};
struct Base_1413ACF30
{
    virtual ~Base_1413ACF30() {}
};
struct Object_1413ACF30 : Base_1413ACF30, SecondBase_1413ACF30
{
    MemberA_1413ACF30 t010;                 // 0x010
    MemberB_1413ACF30 t130;                 // 0x130
    Vector_1413ACF30 t150;                  // 0x150
    MemberC_1413ACF30 t170;                 // 0x170
    MemberC_1413ACF30 t180;                 // 0x180
    MemberC_1413ACF30 t190;                 // 0x190

    Object_1413ACF30();
    ~Object_1413ACF30() override { sub_0000000140821320(); sub_0000000140820280(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1413ACF30::Object_1413ACF30() {}

// 0x00000001413ACF30 thunk vdtor:Object_1413ACF30
