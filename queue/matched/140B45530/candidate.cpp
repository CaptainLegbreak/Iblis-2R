extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct D2Record140B45530Strc
{
    unsigned char pad0x00[0xB8];        // 0x00
    long volatile nValue;               // 0xB8
};

// Atomically stores argument 2 in the record.
// 0x0000000140B45530
void sub_0000000140B45530(D2Record140B45530Strc* pRecord, long nValue)
{
    _InterlockedExchange(&pRecord->nValue, nValue);
}
