#include <new>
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

struct Record_140C9C730
{
    Locked_140C9C730 tFirst;                // 0x00
    Locked_140C9C730 tSecond;               // 0x10
    Locked_140C9C730 tThird;                // 0x20
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C

};

// Copies the record, locking each of its three references.
// 0x0000000140C9C730
static __declspec(noinline) Record_140C9C730* sub_0000000140C9C730(Record_140C9C730* pThis, const Record_140C9C730* pOther)
{
    new (&pThis->tFirst) Locked_140C9C730(pOther->tFirst);
    new (&pThis->tSecond) Locked_140C9C730(pOther->tSecond);
    new (&pThis->tThird) Locked_140C9C730(pOther->tThird);
    pThis->n30 = pOther->n30;
    pThis->n34 = pOther->n34;
    pThis->n38 = pOther->n38;
    pThis->n3C = pOther->n3C;
    return pThis;
}

struct String_0000000140111C30
{
    void* aData[2];

    String_0000000140111C30(const String_0000000140111C30& other);   // 0x0000000140111C30
};
typedef unsigned long long size_t;
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417936A0[];   // 0x00000001417936A0

struct Bound_140C9FEC0
{
    String_0000000140111C30 tFirst;               // 0x00
    char unk0x10[0xB8 - 0x10];
    Record_140C9C730 tSecond;              // 0xB8
};
struct Event140C9FEC0
{
    void** pVTable;                         // 0x00
    Bound_140C9FEC0 tBound;                 // 0x08
};

__forceinline void CopyBound_140C9FEC0(Bound_140C9FEC0* pTo, const Bound_140C9FEC0* pFrom)
{
    new (&pTo->tFirst) String_0000000140111C30(pFrom->tFirst);
    sub_0000000140C9C730(&pTo->tSecond, &pFrom->tSecond);
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140C9FEC0
Event140C9FEC0* sub_0000000140C9FEC0(const Event140C9FEC0* pThis, Event140C9FEC0* pWhere)
{
    const Bound_140C9FEC0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C9FEC0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001417936A0;
    return pWhere;
}
