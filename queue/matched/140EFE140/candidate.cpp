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

void sub_0000000140EDD590(char* pBuffer, void* pData);   // 0x0000000140EDD590

struct Source_140EFE140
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

struct LockGuard_140EFE140
{
    CRITICAL_SECTION* pLock;

    explicit LockGuard_140EFE140(CRITICAL_SECTION* pLock_) : pLock(pLock_)
    {
        EnterCriticalSection(pLock);
    }

    ~LockGuard_140EFE140()
    {
        LeaveCriticalSection(pLock);
    }
};

struct Owner_140EFE140
{
    char _unk0x00[0x60];
    Source_140EFE140* pSource;              // 0x60
    void* pFirst;                           // 0x68
    char aSecond[8];                        // 0x70
};

// Fills a local 64-byte buffer from the owner's source, then under the source's lock flushes what it has pending to
// the target and clears its counters.
// 0x0000000140EFE140
void sub_0000000140EFE140(Owner_140EFE140* pOwner, void* pTarget)
{
    char aBuffer[0x40];
    sub_0000000140EDD590(aBuffer, pOwner->pSource->pData);
    Source_140EFE140* pSource = pOwner->pSource;
    void* pFirst = pOwner->pFirst;
    LockGuard_140EFE140 tGuard(&pSource->tLock);
    if (pSource->nPending)
    {
        pSource->Flush(pTarget, pFirst, pOwner->aSecond);
        pSource->nPending = 0;
        pSource->nCountA = 0;
        pSource->nCountB = 0;
    }
}
