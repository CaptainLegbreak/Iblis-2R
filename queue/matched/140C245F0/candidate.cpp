#include <intrin.h>

extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_140C20C60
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
struct Locked_140C20C60
{
    void* pObject;
    RefCount_140C20C60* pRefCount;

    Locked_140C20C60(const Locked_140C20C60& other)
    {
        pObject = other.pObject;
        pRefCount = other.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

namespace
{
struct Record_140C20C60
{
    Locked_140C20C60 tFirst;                // 0x00
    Locked_140C20C60 tSecond;               // 0x10
    Locked_140C20C60 tThird;                // 0x20
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C

    Record_140C20C60(const Record_140C20C60& other);
};

// The verified copy constructor, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140C20C60
__declspec(noinline) Record_140C20C60::Record_140C20C60(const Record_140C20C60& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird), n30(other.n30), n34(other.n34), n38(other.n38), n3C(other.n3C)
{
}
}

struct Object_0000000140C20D20;
void sub_0000000140C20DE0(Object_0000000140C20D20* pOwner);   // 0x0000000140C20DE0

void sub_0000000140C20020(Locked_140C20C60* pFirst, Locked_140C20C60* pSecond, Locked_140C20C60* pThird,
                          Locked_140C20C60* pTarget, int n30, int n34, int n38, int n3C);   // 0x0000000140C20020

// The task's arguments: the record and the target it acts on.
struct Job_140C245F0
{
    Record_140C20C60 tRecord;               // 0x00
    Locked_140C20C60 tTarget;               // 0x40
};

struct Task_140C245F0
{
    void* pVtbl;                            // 0x00
    Job_140C245F0 tJob;                     // 0x08
};

// Runs the task: copies its record (locking the references) and, when its target is still alive, passes them on to
// 0x140C20020. Always true.
// 0x0000000140C245F0
bool sub_0000000140C245F0(Task_140C245F0* pThis)
{
    Job_140C245F0 tJob(pThis->tJob);
    if (tJob.tTarget.pObject)
        sub_0000000140C20020(&tJob.tRecord.tFirst, &tJob.tRecord.tSecond, &tJob.tRecord.tThird, &tJob.tTarget,
                             tJob.tRecord.n30, tJob.tRecord.n34, tJob.tRecord.n38, tJob.tRecord.n3C);
    sub_0000000140C20DE0(reinterpret_cast<Object_0000000140C20D20*>(&tJob.tRecord));
    return true;
}
