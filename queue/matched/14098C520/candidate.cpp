struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_000000014098C520Strc
{
    char pad0[0x18];
    void* pBuffer;                          // 0x18
    char pad20[0x2C - 0x20];
    long volatile nRefCount;                // 0x2C
};

struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload);   // 0x0000000140A15F10
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern Registry_140A15F10 g_0000000141D0C9E8;   // 0x0000000141D0C9E8
extern _RTL_SRWLOCK g_0000000141E50988;   // 0x0000000141E50988
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E508F0;   // 0x0000000141E508F0

// Drops one reference; on the last one releases the buffer at +0x18 (passing 8 to 0x140A15F10) and returns the object to its pool under the lock.
// 0x000000014098C520
void sub_000000014098C520(sub_000000014098C520Strc* p)
{
    if (_InterlockedExchangeAdd(&p->nRefCount, -1) == 1 && p)
    {
        if (p->pBuffer)
            sub_0000000140A15F10(&g_0000000141D0C9E8, 8, p->pBuffer);
        AcquireSRWLockExclusive(&g_0000000141E50988);
        sub_0000000140BC8180(&g_0000000141E508F0, (char*)p);
        ReleaseSRWLockExclusive(&g_0000000141E50988);
    }
}
