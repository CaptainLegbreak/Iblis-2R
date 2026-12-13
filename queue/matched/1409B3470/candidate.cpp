// 0x00000001409B3470  lane 2r-djd1
// Copy constructor: installs the vtable, shares the source's reference-counted owner (taking a reference), copies
// the two embedded parts with their own copy constructor and copies the trailing int.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct sub_00000001409AB290Strc
{
    char pad0[0x1B04];
    long volatile nRefCount;
};

struct OwnerRef_1409B3470
{
    sub_00000001409AB290Strc* pOwner;

    OwnerRef_1409B3470(const OwnerRef_1409B3470& other) : pOwner(other.pOwner)
    {
        if (pOwner)
            _InterlockedIncrement(&pOwner->nRefCount);
    }
};

extern const char g_0000000141761038[];   // 0x0000000141761038

struct Part_1409B34E0
{
    char aData[0x98];

    Part_1409B34E0(const Part_1409B34E0& other);   // 0x00000001409B34E0
};

struct Object_1409B3470
{
    const void* pVtbl;                     // +0x000
    OwnerRef_1409B3470 tOwner;             // +0x008
    Part_1409B34E0 tFirst;                 // +0x010
    Part_1409B34E0 tSecond;                // +0x0A8
    int n140;                              // +0x140

    Object_1409B3470(const Object_1409B3470& other);
};

// 0x00000001409B3470
Object_1409B3470::Object_1409B3470(const Object_1409B3470& other)
    : pVtbl(g_0000000141761038), tOwner(other.tOwner), tFirst(other.tFirst), tSecond(other.tSecond), n140(other.n140)
{
}
