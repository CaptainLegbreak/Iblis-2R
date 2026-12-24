struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140919980Strc
{
    char pad0[0x18];
    void* pBuffer;                          // 0x18
    char pad20[0x2C - 0x20];
    long volatile nRefCount;                // 0x2C
};

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern _RTL_SRWLOCK g_0000000141D616D8;   // 0x0000000141D616D8
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D61640;   // 0x0000000141D61640

// Drops one reference; on the last one releases the buffer at +0x18 (passing 8 to 0x1409A3300) and returns the object to its pool under the lock.
// 0x0000000140919980
void sub_0000000140919980(sub_0000000140919980Strc* p)
{
    if (_InterlockedExchangeAdd(&p->nRefCount, -1) == 1 && p)
    {
        if (p->pBuffer)
            sub_00000001409A3300(&g_0000000141C1D818, 8, p->pBuffer);
        AcquireSRWLockExclusive(&g_0000000141D616D8);
        sub_0000000140B4DDE0(&g_0000000141D61640, (char*)p);
        ReleaseSRWLockExclusive(&g_0000000141D616D8);
    }
}
