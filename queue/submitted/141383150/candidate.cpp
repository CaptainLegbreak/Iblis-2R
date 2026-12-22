extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
void sub_0000000141381A80(void* p);   // 0x0000000141381A80
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Settings_141383150
{
    char pad000[0xA8];
    unsigned int nFlagsLow : 4;             // 0xA8
    unsigned int bFlag : 1;                 // 0xA8 bit 4
    unsigned int nFlagsHigh : 27;                    // 0xA8
    char pad0AC[0x17C - 0xAC];
    int nRetries;                           // 0x17C
};
struct Context_141383150
{
    char pad000[0x200];
    Settings_141383150* pSettings;          // 0x200
    char pad208[0x328 - 0x208];
    unsigned int nValue;                    // 0x328
    char pad32C[0x398 - 0x32C];
    unsigned long long nBucketCount;        // 0x398
    Node_140CA9E50** ppBuckets;             // 0x3A0
    char pad3A8[0x3B8 - 0x3A8];
    int nRetries;                           // 0x3B8
};
struct Request_141383150
{
    char pad00[8];
    Context_141383150* pContext;            // 0x08
    char pad10[0x48 - 0x10];
    String_140CA9E50* pKey;                 // 0x48
};

inline bool Contains_141383150(Context_141383150* pContext, const String_140CA9E50* pKey)
{
    Node_140CA9E50** ppBuckets = pContext->ppBuckets;
    if (!ppBuckets)
        return false;
    Node_140CA9E50** ppBucket = &ppBuckets[sub_0000000140064860(pKey->pData, pKey->nSize) & (pContext->nBucketCount - 1)];
    return *sub_0000000140069FB0(0, ppBucket, pKey) != 0;
}

// Stores half of the given value on the context. When the request's key is not in the context's table, a retry is
// used up and, while retries remain, the context starts over; otherwise the retry count is reset from the settings.
// 0x0000000141383150
void sub_0000000141383150(Request_141383150* pThis, unsigned int* pValue)
{
    pThis->pContext->nValue = *pValue >> 1;
    Context_141383150* pContext = pThis->pContext;
    String_140CA9E50* pKey = pThis->pKey;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    if (!Contains_141383150(pContext, pKey))
    {
        if (--pContext->nRetries > 0)
        {
            sub_0000000141381A80(pThis->pContext);
            return;
        }
    }
    Context_141383150* pCurrent = pThis->pContext;
    if (pCurrent->pSettings && (bool)pCurrent->pSettings->bFlag && g_0000000141EBD620)
        GetCurrentThreadId();
    pThis->pContext->nRetries = pCurrent->pSettings->nRetries;
}
