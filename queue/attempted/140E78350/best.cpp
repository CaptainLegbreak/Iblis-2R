// 0x0000000140E78350  under the owner's lock, sets bit 1 in the current buffer's flag byte of every listed index
// (skipping repeats of the previous index and the invalid index), and raises the owner's dirty flag if any was set.
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct _RTL_CRITICAL_SECTION;
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60

struct IndexList_140E78350
{
    unsigned int* pData;                    // 0x00
    unsigned int nCount;                    // 0x08
};

struct Buffer_140E78350
{
    char pad00[0x48];
    unsigned char* pFlags;                  // 0x48
};

struct Buffers_140E78350
{
    char pad00[0x08];
    Buffer_140E78350** ppBuffers;           // 0x08
    unsigned int nBuffers;                  // 0x10
    char pad14[0x04];
    unsigned int nCurrent;                  // 0x18
    char pad1C[0x04];
    char tLock[0x08];                       // 0x20  SRWLOCK
};

struct Owner_140E78350
{
    char pad000[0x1B0];
    char tSection[0x28];                    // 0x1B0  CRITICAL_SECTION
    char pad1D8[0x288 - 0x1D8];
    long nDirty;                            // 0x288
    char pad28C[0x04];
    Buffers_140E78350* pBuffers;            // 0x290

    void sub_0000000140E78350(IndexList_140E78350* pList);
};

// 0x0000000140E78350
void Owner_140E78350::sub_0000000140E78350(IndexList_140E78350* pList)
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)tSection);
    if (pBuffers->nBuffers > 1)
        AcquireSRWLockShared((_RTL_SRWLOCK*)pBuffers->tLock);
    Buffer_140E78350* pBuffer = pBuffers->ppBuffers[pBuffers->nCurrent];
    bool bChanged = false;
    unsigned int nPrevious = 0xFFFFFFFF;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        unsigned int nIndex = pList->pData[i];
        if (nIndex != nPrevious && nIndex != g_0000000141C48F60)
        {
            pBuffer->pFlags[nIndex] |= 2;
            nPrevious = nIndex;
            bChanged = true;
        }
    }
    if (bChanged)
        _InterlockedExchange(&nDirty, bChanged);
    if (pBuffers->nBuffers > 1)
        ReleaseSRWLockShared((_RTL_SRWLOCK*)pBuffers->tLock);
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)tSection);
}
