extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct D2Record1407C2240Strc
{
    void* pUnknown;                     // 0x00
    long volatile nRefCount;            // 0x08
};

// Atomically increments the record's reference count.
// 0x00000001407C2240
void sub_00000001407C2240(D2Record1407C2240Strc* pRecord)
{
    _InterlockedIncrement(&pRecord->nRefCount);
}
