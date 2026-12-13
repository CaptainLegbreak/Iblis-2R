struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Buffer_140F0A5F0 { unsigned int nCount; unsigned char aData[1]; };

struct LockGuard_140F0A5F0
{
    CRITICAL_SECTION* pLock;
    LockGuard_140F0A5F0(CRITICAL_SECTION* pNewLock) : pLock(pNewLock) { EnterCriticalSection(pLock); }
    ~LockGuard_140F0A5F0() { LeaveCriticalSection(pLock); }
};

struct Object_140F0A5F0
{
    char pad00[0x28];
    unsigned char bFlag;                    // 0x28
    char pad29[0x3];
    long volatile nState;                   // 0x2C
    char pad30[0x20];
    Buffer_140F0A5F0* pBuffer;              // 0x50
    unsigned char bValue;                   // 0x58
};

// 0x0000000140F0A5F0
void sub_0000000140F0A5F0(Object_140F0A5F0* pThis)
{
    _InterlockedExchange(&pThis->nState, pThis->nState & 0x3FFFFFFF);
    Buffer_140F0A5F0* pBuffer = pThis->pBuffer;
    pThis->bFlag = 0;
    LockGuard_140F0A5F0 tGuard((CRITICAL_SECTION*)((char*)pBuffer - 0x28));
    pBuffer->aData[pThis->pBuffer->nCount] = pThis->bValue;
    pThis->pBuffer->nCount++;
}
