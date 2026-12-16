extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" int __cdecl memcmp(const void* pBuf1, const void* pBuf2, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

// The host constant "us.actual.battle.net"; its length is taken from the array bound, guarded by its first byte.
extern const char g_000000014178E9E8[21];   // 0x000000014178E9E8

struct Session_14138CFE0
{
    char aUnk00[0xA8];
    unsigned int nFlags;            // 0xA8
    char aUnkAC[0x1A0 - 0xAC];
    const char* pHost;              // 0x1A0
    unsigned long long nHostLength; // 0x1A8
};

struct Object_14138CFE0
{
    void* pUnknown;                 // 0x00
    Session_14138CFE0* pSession;    // 0x08
};

template <unsigned long long N>
inline int Compare_14138CFE0(const char* pLeft, unsigned long long nLeft, const char (&pRight)[N])
{
    unsigned long long nRight = pRight[0] ? N - 1 : 0;
    unsigned long long nCount = nRight >= nLeft ? nLeft : nRight;
    if (nCount)
    {
        int nResult = memcmp(pLeft, pRight, nCount);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

// True when the session's host is the US battle.net host.
// 0x000000014138CFE0
bool sub_000000014138CFE0(Object_14138CFE0* pObject)
{
    Session_14138CFE0* pSession = pObject->pSession;
    if (pSession && (bool)((pSession->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    Session_14138CFE0* pCurrent = pObject->pSession;
    return Compare_14138CFE0(pCurrent->pHost, pCurrent->nHostLength, g_000000014178E9E8) == 0;
}
