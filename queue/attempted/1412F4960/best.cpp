extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
void sub_00000001412F3230(void* p);   // 0x00000001412F3230
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Settings_1412F4960
{
    char pad000[0xA8];
    unsigned int nFlagsLow : 4;             // 0xA8
    unsigned int bFlag : 1;                 // 0xA8 bit 4
    unsigned int nFlagsHigh : 27;                    // 0xA8
    char pad0AC[0x17C - 0xAC];
    int nRetries;                           // 0x17C
};
struct Context_1412F4960
{
    char pad000[0x200];
    Settings_1412F4960* pSettings;          // 0x200
    char pad208[0x328 - 0x208];
    unsigned int nValue;                    // 0x328
    char pad32C[0x398 - 0x32C];
    unsigned long long nBucketCount;        // 0x398
    Node_140C2E2D0** ppBuckets;             // 0x3A0
    char pad3A8[0x3B8 - 0x3A8];
    int nRetries;                           // 0x3B8
};
struct Request_1412F4960
{
    char pad00[8];
    Context_1412F4960* pContext;            // 0x08
    char pad10[0x48 - 0x10];
    String_140C2E2D0* pKey;                 // 0x48
};

inline bool Contains_1412F4960(Context_1412F4960* pContext, const String_140C2E2D0* pKey)
{
    Node_140C2E2D0** ppBuckets = pContext->ppBuckets;
    if (!ppBuckets)
        return false;
    Node_140C2E2D0** ppBucket = &ppBuckets[sub_000000014005F960(pKey->pData, pKey->nSize) & (pContext->nBucketCount - 1)];
    return *sub_0000000140064A60(0, ppBucket, pKey) != 0;
}

// Stores half of the given value on the context. When the request's key is not in the context's table, a retry is
// used up and, while retries remain, the context starts over; otherwise the retry count is reset from the settings.
// 0x00000001412F4960
void sub_00000001412F4960(Request_1412F4960* pThis, unsigned int* pValue)
{
    pThis->pContext->nValue = *pValue >> 1;
    Context_1412F4960* pContext = pThis->pContext;
    String_140C2E2D0* pKey = pThis->pKey;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    if (!Contains_1412F4960(pContext, pKey))
    {
        if (--pContext->nRetries > 0)
        {
            sub_00000001412F3230(pThis->pContext);
            return;
        }
    }
    Context_1412F4960* pCurrent = pThis->pContext;
    if (pCurrent->pSettings && (bool)pCurrent->pSettings->bFlag && g_0000000141DCE268)
        GetCurrentThreadId();
    pThis->pContext->nRetries = pCurrent->pSettings->nRetries;
}
