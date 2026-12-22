#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Context_14131C010;
void* sub_000000014131BF80(void* pObject);   // 0x000000014131BF80
struct Context_14131C010
{
    void sub_000000014131BE60(void* pValue);   // 0x000000014131BE60
};
struct Table_14084BAD0;
void sub_000000014084BAD0(Table_14084BAD0* pThis);   // 0x000000014084BAD0
struct SharedPtr_140548190 { void* pObject; void* pCount; };
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190
struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30
struct Map_14131EF90;
void sub_000000014131EF90(Map_14131EF90* pMap);   // 0x000000014131EF90
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510

struct MemberA_14131C010
{
    char data[0x20];

    __forceinline ~MemberA_14131C010() { sub_0000000140095510((Map_140095510*)this); }
};
struct MemberB_14131C010
{
    char data[0x28];

    __forceinline ~MemberB_14131C010() { sub_000000014131EF90((Map_14131EF90*)this); }
};
struct MemberC_14131C010
{
    char data[0x18];

    __forceinline ~MemberC_14131C010() { sub_000000014005CC30((Array_14005CC30*)this); }
};
struct MemberD_14131C010
{
    char data[0x28];

    __forceinline ~MemberD_14131C010() { sub_000000014084BAD0((Table_14084BAD0*)this); }
};

struct Vector_14131C010
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_14131C010()
    {
        sub_0000000140548190(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            SharedPtr_140548190* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Base_14131C010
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
    virtual ~Base_14131C010() {}
};
struct Object_14131C010 : Base_14131C010
{
    MemberA_14131C010 t008;                 // 0x08
    MemberB_14131C010 t028;                 // 0x28
    MemberC_14131C010 t050;                 // 0x50
    Vector_14131C010 t068;                  // 0x68
    MemberD_14131C010 t080;                 // 0x80

    Object_14131C010();
    void Vf0() override;   // 0x000000014131C100
    void Vf1() override;   // 0x000000014131C5A0
    void Vf2() override;   // 0x000000014131C600
    void Vf3() override;   // 0x000000014131C650
    void Vf4() override;   // 0x000000014131C6D0
    void Vf5() override;   // 0x000000014005F300
    void Vf6() override;   // 0x000000014131BB30
    void Vf7() override;   // 0x000000014131C720
    void Vf8() override;   // 0x000000014131C540
    void Vf9() override;   // 0x000000014131C560
    ~Object_14131C010() override { Context_14131C010& t = *(Context_14131C010*)sub_000000014131BF80(this); t.sub_000000014131BE60(this); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14131C010::Object_14131C010() {}

// 0x000000014131C010 thunk vdtor:Object_14131C010
