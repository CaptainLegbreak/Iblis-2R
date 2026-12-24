#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Context_141295A60;
void* sub_00000001412959D0(void* pObject);   // 0x00000001412959D0
struct Context_141295A60
{
    void sub_00000001412958B0(void* pValue);   // 0x00000001412958B0
};
struct Table_1407DA990;
void sub_00000001407DA990(Table_1407DA990* pThis);   // 0x00000001407DA990
struct SharedPtr_1404D9940 { void* pObject; void* pCount; };
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40
struct Map_1412989E0;
void sub_00000001412989E0(Map_1412989E0* pMap);   // 0x00000001412989E0
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00

struct MemberA_141295A60
{
    char data[0x20];

    __forceinline ~MemberA_141295A60() { sub_0000000140084B00((Map_140084B00*)this); }
};
struct MemberB_141295A60
{
    char data[0x28];

    __forceinline ~MemberB_141295A60() { sub_00000001412989E0((Map_1412989E0*)this); }
};
struct MemberC_141295A60
{
    char data[0x18];

    __forceinline ~MemberC_141295A60() { sub_000000014005CC40((Array_14005CC40*)this); }
};
struct MemberD_141295A60
{
    char data[0x28];

    __forceinline ~MemberD_141295A60() { sub_00000001407DA990((Table_1407DA990*)this); }
};

struct Vector_141295A60
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_141295A60()
    {
        sub_00000001404D9940(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            SharedPtr_1404D9940* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Base_141295A60
{
    virtual void Vf0() = 0;
    virtual void Vf1() = 0;
    virtual void Vf2() = 0;
    virtual void Vf3() = 0;
    virtual void Vf4() = 0;
    virtual void Vf5() = 0;
    virtual void Vf6() = 0;
    virtual void Vf7() = 0;
    virtual void Vf8() = 0;
    virtual void Vf9() = 0;
    virtual ~Base_141295A60() {}
};
struct Object_141295A60 : Base_141295A60
{
    MemberA_141295A60 t008;                 // 0x08
    MemberB_141295A60 t028;                 // 0x28
    MemberC_141295A60 t050;                 // 0x50
    Vector_141295A60 t068;                  // 0x68
    MemberD_141295A60 t080;                 // 0x80

    Object_141295A60();
    void Vf0() override;   // 0x0000000141295B50
    void Vf1() override;   // 0x0000000141295FF0
    void Vf2() override;   // 0x0000000141296050
    void Vf3() override;   // 0x00000001412960A0
    void Vf4() override;   // 0x0000000141296120
    void Vf5() override;   // 0x000000014005F0E0
    void Vf6() override;   // 0x0000000141295580
    void Vf7() override;   // 0x0000000141296170
    void Vf8() override;   // 0x0000000141295F90
    void Vf9() override;   // 0x0000000141295FB0
    ~Object_141295A60() override { Context_141295A60& t = *(Context_141295A60*)sub_00000001412959D0(this); t.sub_00000001412958B0(this); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141295A60::Object_141295A60() {}

// 0x0000000141295A60 thunk vdtor:Object_141295A60
