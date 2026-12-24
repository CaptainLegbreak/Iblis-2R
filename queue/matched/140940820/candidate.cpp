// 0x0000000140940820  lane 2r-djd1
// Copy constructor: installs the vtable, shares the source's reference-counted owner (taking a reference), copies
// the two embedded parts with their own copy constructor and copies the trailing int.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct sub_0000000140938640Strc
{
    char pad0[0x1B04];
    long volatile nRefCount;
};

struct OwnerRef_140940820
{
    sub_0000000140938640Strc* pOwner;

    OwnerRef_140940820(const OwnerRef_140940820& other) : pOwner(other.pOwner)
    {
        if (pOwner)
            _InterlockedIncrement(&pOwner->nRefCount);
    }
};

extern const char g_0000000141673DE8[];   // 0x0000000141673DE8

struct Part_140940890
{
    char aData[0x98];

    Part_140940890(const Part_140940890& other);   // 0x0000000140940890
};

struct Object_140940820
{
    const void* pVtbl;                     // +0x000
    OwnerRef_140940820 tOwner;             // +0x008
    Part_140940890 tFirst;                 // +0x010
    Part_140940890 tSecond;                // +0x0A8
    int n140;                              // +0x140

    Object_140940820(const Object_140940820& other);
};

// 0x0000000140940820
Object_140940820::Object_140940820(const Object_140940820& other)
    : pVtbl(g_0000000141673DE8), tOwner(other.tOwner), tFirst(other.tFirst), tSecond(other.tSecond), n140(other.n140)
{
}
