// Resets the session block of the record (atomic exchanges: +0x50CBF8 = 0, +0x50CBE8 = -1, +0x50CBF0 = null), then
// hands 0x14177F6A0's object to 0x14178B5A0. Written from the disassembly.

extern "C" long _InterlockedExchange(volatile long* pTarget, long nValue);
extern "C" long long _InterlockedExchange64(volatile long long* pTarget, long long nValue);
#pragma intrinsic(_InterlockedExchange, _InterlockedExchange64)

void* sub_000000014177F6A0(void* pRecord);   // 0x000000014177F6A0
void sub_000000014178B5A0(void* pObject);   // 0x000000014178B5A0

// 0x00000001413F6F70
void sub_00000001413F6F70(unsigned char* pRecord)
{
    _InterlockedExchange(reinterpret_cast<volatile long*>(pRecord + 0x50CBF8), 0);
    _InterlockedExchange(reinterpret_cast<volatile long*>(pRecord + 0x50CBE8), -1);
    _InterlockedExchange64(reinterpret_cast<volatile long long*>(pRecord + 0x50CBF0), 0);
    sub_000000014178B5A0(sub_000000014177F6A0(pRecord));
}
