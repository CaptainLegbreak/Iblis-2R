void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140B33FE0(void* pState, void* pResult);   // 0x0000000140B33FE0

// the error names
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640

struct Tracker_140B29E90
{
    void* p00;                              // 0x00
    char tState[1];                         // 0x08
};

struct Request_140B29E90
{
    void* pOp;                              // 0x00
};

struct Result_140B29E90
{
    int nStatus;                            // 0x00
};

struct FileTact_140B29E90
{
    void* pVtbl;                            // 0x000
    const char* szName;                     // 0x008
    char unk0x010[0x138 - 0x10];
    Tracker_140B29E90* pTracker;            // 0x138

    Result_140B29E90 GetResult(const Request_140B29E90& tRequest);
};

// The result of an async read: 1 when it succeeded; otherwise the error is logged with the file's name and 2 comes back.
// 0x0000000140B29E90
Result_140B29E90 FileTact_140B29E90::GetResult(const Request_140B29E90& tRequest)
{
    unsigned char nError;
    if (!pTracker)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to get the result of async op. Invalid tact instance.");
        nError = 3;
    }
    else
    {
        nError = ((unsigned char (*)(void*, void*))sub_0000000140B33FE0)(pTracker->tState, tRequest.pOp);
        if (!nError)
        {
            Result_140B29E90 tResult;
            tResult.nStatus = 1;
            return tResult;
        }
    }
    sub_0000000140BD1C10("FileTact", 4, "<>", 0, "AsyncResult for: %s | Error (%u): %s", szName, (unsigned int)nError, g_0000000141D1C640[nError]);
    Result_140B29E90 tResult;
    tResult.nStatus = 2;
    return tResult;
}
