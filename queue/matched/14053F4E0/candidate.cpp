// 0x000000014053F4E0  lane 2r-djd1
// Copies an object: the base part through 0x14053F550, then the weak reference at 0x120/0x128, which it locks
// (taking a use only while the count is non-zero, as std::_Ref_count_base::_Incref_nz does) and clears when expired.
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_14053F4E0
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Payload_1407D6B20
{
    void* aData[2];

    Payload_1407D6B20(const Payload_1407D6B20& other);   // 0x000000014053F550
};

struct Object_14053F4E0
{
    Payload_1407D6B20 tBase;                // 0x000
    unsigned char pad010[0x110];
    void* pObject;                          // 0x120
    RefCount_14053F4E0* pRefCount;          // 0x128

    Object_14053F4E0(const Object_14053F4E0& other);
};

// 0x000000014053F4E0
Object_14053F4E0::Object_14053F4E0(const Object_14053F4E0& other)
    : tBase(other.tBase)
{
    pObject = other.pObject;
    pRefCount = other.pRefCount;
    if (pRefCount && !pRefCount->IncrefNz())
        pObject = nullptr;
}
