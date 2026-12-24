#include "D2R/Allocator.h"

struct PointerArray_1404D6D60;
void sub_00000001404D6D60(PointerArray_1404D6D60* pArray);   // 0x00000001404D6D60
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Object_1409AD7D0;
void sub_00000001409AD7D0(Object_1409AD7D0* pThis);   // 0x00000001409AD7D0
struct Resources_1409C8530;
void sub_00000001409C8530(Resources_1409C8530* pThis);   // 0x00000001409C8530

extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

struct MemberA_1409C9720 { char data[0x298]; __forceinline ~MemberA_1409C9720() { sub_00000001409C8530((Resources_1409C8530*)this); } };
struct MemberB_1409C9720 { char data[0x1E8]; __forceinline ~MemberB_1409C9720() { sub_00000001409AD7D0((Object_1409AD7D0*)this); } };
struct MemberC_1409C9720 { char data[0x38]; __forceinline ~MemberC_1409C9720() { Member_14006EFD0((D2BucketTable*)this); } };
struct MemberD_1409C9720 { char data[0x18]; __forceinline ~MemberD_1409C9720() { sub_00000001404D6D60((PointerArray_1404D6D60*)this); } };

// Counts the jobs still running; its destructor waits for the last one.
struct Pending_1409C9720
{
    void* volatile pPending;                // 0x00
    char unk0x08[0x30];

    __forceinline ~Pending_1409C9720()
    {
        while (pPending)
            _mm_pause();
    }
};

struct Base_1409C9720
{
    virtual ~Base_1409C9720() {}
};
struct Object_1409C9720 : Base_1409C9720
{
    char unk0x008[0x30];
    MemberA_1409C9720 t038;                 // 0x038
    MemberB_1409C9720 t2D0;                 // 0x2D0
    MemberC_1409C9720 t4B8;                 // 0x4B8
    Pending_1409C9720 t4F0;                 // 0x4F0
    MemberD_1409C9720 t528;                 // 0x528

    Object_1409C9720();
    ~Object_1409C9720() override { sub_00000001409C9D00(); }
    void sub_00000001409C9D00();            // 0x00000001409C9D00
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1409C9720::Object_1409C9720() {}

// 0x00000001409C9720 thunk vdtor:Object_1409C9720
