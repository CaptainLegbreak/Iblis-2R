union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// The engine clock in nanoseconds (inlined).
inline unsigned long long GetNanoseconds_1404A2F80()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141C2D860();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Request_1404A2F80
{
    char aUnk00[0xC];
    int nState;                      // 0x0C
    void* pOwner;                    // 0x10
    char aUnk18[8];
    unsigned long long nStartTime;   // 0x20
    void* pPending;                  // 0x28
};

// Stamps the start time on a request in state 3 that belongs to this owner and has neither a start time nor
// pending work yet.
// 0x00000001404A2F80
void sub_00000001404A2F80(Request_1404A2F80* pRequest, void* pOwner)
{
    if (pRequest->nState == 3 && pRequest->pOwner == pOwner && pOwner && !pRequest->nStartTime && !pRequest->pPending)
        pRequest->nStartTime = GetNanoseconds_1404A2F80();
}
