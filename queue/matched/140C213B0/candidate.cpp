// The leaderboard's server-time reply: works out how far this machine's clock is from the server's, keeps that, and
// tells the waiting callback. A failed request is logged and passed on with its error.
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;                     // 0x00
    unsigned int dwHighDateTime;                    // 0x04
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct FunctionImplBase_140C213B0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual void Invoke(const unsigned long long& nError, const char* const& szMessage, const long long& nTime) = 0;
};
// A type-erased callable: bit 0 set means the slot holds a heap pointer; clear means the object lives in the slot.
struct Function_140C213B0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    __forceinline FunctionImplBase_140C213B0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_140C213B0*)(nValue & ~1ull) : (FunctionImplBase_140C213B0*)this;
    }
    __forceinline void Call(unsigned long long nError, const char* szMessage, long long nTime)
    {
        Get()->Invoke(nError, szMessage, nTime);
    }
    __forceinline void operator()(const unsigned long long& nError, const char* const& szMessage, const long long& nTime)
    {
        Get()->Invoke(nError, szMessage, nTime);
    }
};
struct Leaderboards_140C213B0
{
    char pad00000[0x2F040];
    long long nClockOffset;                         // 0x2F040
};
struct Status_140C213B0
{
    unsigned int nError;                            // 0x00
    unsigned int nDetail;                           // 0x04
};
struct Reply_140C213B0
{
    char pad00[0x30];
    unsigned char bHasTime : 1;                     // 0x30
    char pad31[7];
    long long nTime;                                // 0x38
};
struct Request_140C213B0
{
    Function_140C213B0 tCallback;                   // 0x00
    Leaderboards_140C213B0* pOwner;                 // 0x28

    __forceinline void OnReply(const Status_140C213B0& tStatus, const Reply_140C213B0& tReply);
    __forceinline void Fail(unsigned long long nError, const char* szMessage)
    {
        sub_0000000140BD1C10("s_ErrorCat", 4, "<>", 0, "OnLeaderboardFailure error: %lld, message: %s", nError, szMessage);
        tCallback.Call(nError, szMessage, 0);
    }
};
struct Head_140C213B0 { void* pVtbl; };
struct Handler_140C213B0 : Head_140C213B0, Request_140C213B0
{
};
static __forceinline long long Now_140C213B0()
{
    D2FileTimeStrc tTime;
    g_0000000141D1CA40(&tTime);
    union { struct { unsigned int nLow, nHigh; }; long long n; } t;
    t.nHigh = tTime.dwHighDateTime;
    t.nLow = tTime.dwLowDateTime;
    return t.n * 100 + 0x5E6684F4B3960000;
}

static __forceinline bool Failed_140C213B0(const Status_140C213B0& t) { return !(t.nError == 0 && t.nDetail == 0); }
__forceinline void Request_140C213B0::OnReply(const Status_140C213B0& tStatus, const Reply_140C213B0& tReply)
{
    if (!Failed_140C213B0(tStatus) && tReply.bHasTime)
    {
        long long nTime = tReply.nTime;
        pOwner->nClockOffset = nTime - Now_140C213B0();
        tCallback(0, nullptr, nTime);
        return;
    }
    Fail((unsigned long long)tStatus.nError << 32 | tStatus.nDetail, "[INTERNAL] Failed to get server time");
}

// 0x0000000140C213B0
void sub_0000000140C213B0(Handler_140C213B0* pThis, const Status_140C213B0* pStatus, const Reply_140C213B0* pReply)
{
    Request_140C213B0* pRequest = (Request_140C213B0*)((char*)pThis + 8);
    auto t = [=]() { pRequest->OnReply(*pStatus, *pReply); };
    t();
}
