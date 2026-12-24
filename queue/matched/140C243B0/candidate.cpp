#include <new>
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

struct Record_140C20C60
{
    Locked_140C20C60 tFirst;                // 0x00
    Locked_140C20C60 tSecond;               // 0x10
    Locked_140C20C60 tThird;                // 0x20
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C

};

// Copies the record, locking each of its three references.
// 0x0000000140C20C60
static __declspec(noinline) Record_140C20C60* sub_0000000140C20C60(Record_140C20C60* pThis, const Record_140C20C60* pOther)
{
    new (&pThis->tFirst) Locked_140C20C60(pOther->tFirst);
    new (&pThis->tSecond) Locked_140C20C60(pOther->tSecond);
    new (&pThis->tThird) Locked_140C20C60(pOther->tThird);
    pThis->n30 = pOther->n30;
    pThis->n34 = pOther->n34;
    pThis->n38 = pOther->n38;
    pThis->n3C = pOther->n3C;
    return pThis;
}

struct String_00000001400F2880
{
    void* aData[2];

    String_00000001400F2880(const String_00000001400F2880& other);   // 0x00000001400F2880
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A6118[];   // 0x00000001416A6118

struct Bound_140C243B0
{
    String_00000001400F2880 tFirst;               // 0x00
    char unk0x10[0xB8 - 0x10];
    Record_140C20C60 tSecond;              // 0xB8
};
struct Event140C243B0
{
    void** pVTable;                         // 0x00
    Bound_140C243B0 tBound;                 // 0x08
};

__forceinline void CopyBound_140C243B0(Bound_140C243B0* pTo, const Bound_140C243B0* pFrom)
{
    new (&pTo->tFirst) String_00000001400F2880(pFrom->tFirst);
    sub_0000000140C20C60(&pTo->tSecond, &pFrom->tSecond);
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140C243B0
Event140C243B0* sub_0000000140C243B0(const Event140C243B0* pThis, Event140C243B0* pWhere)
{
    const Bound_140C243B0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140C243B0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001416A6118;
    return pWhere;
}
