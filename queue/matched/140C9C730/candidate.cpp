extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_140C9C730
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // Takes a use only while the count is non-zero (std::_Ref_count_base::_Incref_nz).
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

// A pointer locked from a weak reference: cleared when the object has expired.
struct Locked_140C9C730
{
    void* pObject;
    RefCount_140C9C730* pRefCount;

    Locked_140C9C730(const Locked_140C9C730& other)
    {
        pObject = other.pObject;
        pRefCount = other.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Record_140C9C730
{
    Locked_140C9C730 tFirst;                // 0x00
    Locked_140C9C730 tSecond;               // 0x10
    Locked_140C9C730 tThird;                // 0x20
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C

    Record_140C9C730(const Record_140C9C730& other);
};

// Copies the record, locking each of its three references.
// 0x0000000140C9C730
Record_140C9C730::Record_140C9C730(const Record_140C9C730& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird), n30(other.n30), n34(other.n34), n38(other.n38), n3C(other.n3C)
{
}
