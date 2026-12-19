typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140F618C0(char* pBuffer, void* pData);   // 0x0000000140F618C0

struct Source_140F82470
{
    virtual void Flush(void* pTarget, void* pFirst, void* pSecond);
    void* pUnk08;                           // 0x08
    void* pData;                            // 0x10
    char _unk0x18[8];
    CRITICAL_SECTION tLock;                 // 0x20
    char _unk0x48[8];
    int nPending;                           // 0x50
    char _unk0x54[0x0C];
    int nCountA;                            // 0x60
    char _unk0x64[0x0C];
    int nCountB;                            // 0x70
};

struct LockGuard_140F82470
{
    CRITICAL_SECTION* pLock;

    explicit LockGuard_140F82470(CRITICAL_SECTION* pLock_) : pLock(pLock_)
    {
        EnterCriticalSection(pLock);
    }

    ~LockGuard_140F82470()
    {
        LeaveCriticalSection(pLock);
    }
};

struct Owner_140F82470
{
    char _unk0x00[0x60];
    Source_140F82470* pSource;              // 0x60
    void* pFirst;                           // 0x68
    char aSecond[8];                        // 0x70
};

// Fills a local 64-byte buffer from the owner's source, then under the source's lock flushes what it has pending to
// the target and clears its counters.
// 0x0000000140F82470
void sub_0000000140F82470(Owner_140F82470* pOwner, void* pTarget)
{
    char aBuffer[0x40];
    sub_0000000140F618C0(aBuffer, pOwner->pSource->pData);
    Source_140F82470* pSource = pOwner->pSource;
    void* pFirst = pOwner->pFirst;
    LockGuard_140F82470 tGuard(&pSource->tLock);
    if (pSource->nPending)
    {
        pSource->Flush(pTarget, pFirst, pOwner->aSecond);
        pSource->nPending = 0;
        pSource->nCountA = 0;
        pSource->nCountB = 0;
    }
}
