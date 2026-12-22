#include "D2R/Allocator.h"

struct PointerArray_1405455B0;
void sub_00000001405455B0(PointerArray_1405455B0* pArray);   // 0x00000001405455B0
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Object_140A203E0;
void sub_0000000140A203E0(Object_140A203E0* pThis);   // 0x0000000140A203E0
struct Resources_140A3B220;
void sub_0000000140A3B220(Resources_140A3B220* pThis);   // 0x0000000140A3B220

extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

struct MemberA_140A3C410 { char data[0x298]; __forceinline ~MemberA_140A3C410() { sub_0000000140A3B220((Resources_140A3B220*)this); } };
struct MemberB_140A3C410 { char data[0x1E8]; __forceinline ~MemberB_140A3C410() { sub_0000000140A203E0((Object_140A203E0*)this); } };
struct MemberC_140A3C410 { char data[0x38]; __forceinline ~MemberC_140A3C410() { Member_140079D20((D2BucketTable*)this); } };
struct MemberD_140A3C410 { char data[0x18]; __forceinline ~MemberD_140A3C410() { sub_00000001405455B0((PointerArray_1405455B0*)this); } };

// Counts the jobs still running; its destructor waits for the last one.
struct Pending_140A3C410
{
    void* volatile pPending;                // 0x00
    char unk0x08[0x30];

    __forceinline ~Pending_140A3C410()
    {
        while (pPending)
            _mm_pause();
    }
};

struct Base_140A3C410
{
    virtual ~Base_140A3C410() {}
};
struct Object_140A3C410 : Base_140A3C410
{
    char unk0x008[0x30];
    MemberA_140A3C410 t038;                 // 0x038
    MemberB_140A3C410 t2D0;                 // 0x2D0
    MemberC_140A3C410 t4B8;                 // 0x4B8
    Pending_140A3C410 t4F0;                 // 0x4F0
    MemberD_140A3C410 t528;                 // 0x528

    Object_140A3C410();
    ~Object_140A3C410() override { sub_0000000140A3C9F0(); }
    void sub_0000000140A3C9F0();            // 0x0000000140A3C9F0
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140A3C410::Object_140A3C410() {}

// 0x0000000140A3C410 thunk vdtor:Object_140A3C410
