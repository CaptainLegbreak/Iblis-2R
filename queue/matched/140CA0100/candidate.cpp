#include <intrin.h>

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

namespace
{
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

// The verified copy constructor, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140C9C730
__declspec(noinline) Record_140C9C730::Record_140C9C730(const Record_140C9C730& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird), n30(other.n30), n34(other.n34), n38(other.n38), n3C(other.n3C)
{
}
}

struct Object_0000000140C9C7F0;
void sub_0000000140C9C8B0(Object_0000000140C9C7F0* pOwner);   // 0x0000000140C9C8B0

void sub_0000000140C9BAF0(Locked_140C9C730* pFirst, Locked_140C9C730* pSecond, Locked_140C9C730* pThird,
                          Locked_140C9C730* pTarget, int n30, int n34, int n38, int n3C);   // 0x0000000140C9BAF0

// The task's arguments: the record and the target it acts on.
struct Job_140CA0100
{
    Record_140C9C730 tRecord;               // 0x00
    Locked_140C9C730 tTarget;               // 0x40
};

struct Task_140CA0100
{
    void* pVtbl;                            // 0x00
    Job_140CA0100 tJob;                     // 0x08
};

// Runs the task: copies its record (locking the references) and, when its target is still alive, passes them on to
// 0x140C9BAF0. Always true.
// 0x0000000140CA0100
bool sub_0000000140CA0100(Task_140CA0100* pThis)
{
    Job_140CA0100 tJob(pThis->tJob);
    if (tJob.tTarget.pObject)
        sub_0000000140C9BAF0(&tJob.tRecord.tFirst, &tJob.tRecord.tSecond, &tJob.tRecord.tThird, &tJob.tTarget,
                             tJob.tRecord.n30, tJob.tRecord.n34, tJob.tRecord.n38, tJob.tRecord.n3C);
    sub_0000000140C9C8B0(reinterpret_cast<Object_0000000140C9C7F0*>(&tJob.tRecord));
    return true;
}
