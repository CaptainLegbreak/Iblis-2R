extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchange8, _InterlockedExchangeAdd)

extern long g_0000000141E4AFCC;   // 0x0000000141E4AFCC

struct Resource_14084C910
{
    int n00;                            // 0x00
    volatile char nState;               // 0x04
    char pad05[3];
    void* pHandle;                      // 0x08
    void* pExternal;                    // 0x10
    void* pPayload;                     // 0x18
    char pad20[4];
    bool bDetached;                     // 0x24

    // Moves the resource to a new state; leaving a live state (0 or 1) drops the live count of attached resources.
    static void Change(Resource_14084C910* pThis, char nNew)
    {
        unsigned char nOld = _InterlockedExchange8(&pThis->nState, nNew);
        if (!pThis->bDetached && nOld <= 1)
            _InterlockedExchangeAdd(&g_0000000141E4AFCC, -1);
    }
};

struct Data_140854960
{
    char unk0x00[0x08];
    char* pData;                            // 0x08
};

struct Job_140854960;
void sub_000000014084CD60(Job_140854960* pJob, const int* pHeader, int nSize);   // 0x000000014084CD60

struct Job_140854960
{
    Resource_14084C910* pResource;          // 0x00
    char unk0x08[0xC0 - 0x08];
    unsigned long long nOffset;             // 0xC0
    Data_140854960* pFile;                  // 0xC8

    // Parses the data when it starts with the expected magic and marks the resource ready, else failed.
    bool Finish()
    {
        const int* pHeader = (const int*)(pFile->pData + nOffset);
        if (pHeader && *pHeader == 0x2845443C)
        {
            sub_000000014084CD60(this, pHeader, -1);
            Resource_14084C910::Change(pResource, 2);
            return true;
        }
        Resource_14084C910::Change(pResource, 3);
        return false;
    }
};

struct Loader_140854960
{
    char unk0x00[0x08];
    Job_140854960 tJob;                     // 0x08
};

// Finishes loading the job's resource: when its data starts with the expected magic it is parsed and the resource is
// ready (state 2), otherwise the resource has failed (state 3). False for no resource, one released, or a failure.
// 0x0000000140854960
bool sub_0000000140854960(Loader_140854960* pLoader)
{
    Job_140854960* pJob = &pLoader->tJob;
    if (!pJob->pResource || pJob->pResource->nState == 4)
        return false;
    return pJob->Finish();
}
