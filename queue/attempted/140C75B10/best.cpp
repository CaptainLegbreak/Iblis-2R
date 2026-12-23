void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Error_140C6EE40
{
    union { struct { unsigned int nCategory; unsigned int nCode; }; unsigned long long nRaw; };

    bool IsOk() const { return nCategory == 0 && nCode == 0; }
    unsigned long long Packed() const { return ((unsigned long long)(unsigned int)nRaw << 32) | (nRaw >> 32); }
};

// The create-game message the service returns.
struct CreateGameMessage_140C75B10
{
    char pad00[0x38];
    int n38;                                // 0x38
    int n3C;                                // 0x3C
};

struct CreateGameResult_140C75B10
{
    char pad00[0x10];
    unsigned long long nError;              // 0x10
    const char* pMessage;                   // 0x18
    char pad20[0x8];
    int nStatus;                            // 0x28
    char pad2C[0x4];
    int n30;                                // 0x30
    int n34;                                // 0x34
};

struct CreateGameRequest_140C75B10
{
    char pad00[0x40];
    CreateGameResult_140C75B10* pResult;    // 0x40
    char pad48[0x8];
    bool bDone;                             // 0x50

    __forceinline void OnResponse(Error_140C6EE40 tCopy, const CreateGameMessage_140C75B10& tMessage)
    {
        if (tCopy.IsOk())
            OnResult(0, nullptr, tMessage.n38, tMessage.n3C);
        else
            OnResult(tCopy.Packed(), "[INTERNAL] GameDetail - RPC error", tMessage.n38, tMessage.n3C);
    }
    __forceinline void OnResult(unsigned long long nError, const char* pMessage, int n38, int n3C)
    {
        pResult->nError = nError;
        pResult->pMessage = pMessage;
        CreateGameResult_140C75B10* pInfo = pResult;
        if (pInfo)
        {
            pInfo->n30 = n38;
            pInfo->n34 = n3C;
        }
        else
        {
            sub_0000000140BD1C10("CreateGameRequest", 4, "<>", 0, "D2BackendServices: NetworkStateRequest: Create Game: Could not reinterpret request result. Was TriggerInternal called?");
        }
        if (pResult->nError)
            pResult->nStatus = 9;
        bDone = true;
    }
};

struct Counter_140D5BAE0
{
    char pad_0000[0x8];             // 0x00
    volatile int nCount;            // 0x08
};

struct Handler_140C75B10
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    Counter_140D5BAE0* pCounter;                // 0x10
    CreateGameRequest_140C75B10* pRequest;      // 0x18

    bool IsExpired() const { return pCounter ? pCounter->nCount == 0 : true; }
    __forceinline CreateGameRequest_140C75B10* Lock() const { return IsExpired() ? nullptr : pRequest; }
    __forceinline void Handle(Error_140C6EE40 tCopy, const CreateGameMessage_140C75B10& tMessage)
    {
        if (IsExpired())
            return;
        if (tCopy.IsOk())
            pRequest->OnResult(0, nullptr, tMessage.n38, tMessage.n3C);
        else
            pRequest->OnResult(tCopy.Packed(), "[INTERNAL] GameDetail - RPC error", tMessage.n38, tMessage.n3C);
    }
    void OnResponse(const Error_140C6EE40& tError, const CreateGameMessage_140C75B10& tMessage);
};

// While the request is still alive, hands it the service's error (or none) and the created game's two numbers.
// 0x0000000140C75B10
void Handler_140C75B10::OnResponse(const Error_140C6EE40& tError, const CreateGameMessage_140C75B10& tMessage)
{
    const Error_140C6EE40 tCopy = tError;
    if (IsExpired())
        return;
    if (tCopy.IsOk())
        pRequest->OnResult(0, nullptr, tMessage.n38, tMessage.n3C);
    else
        pRequest->OnResult(tCopy.Packed(), "[INTERNAL] GameDetail - RPC error", tMessage.n38, tMessage.n3C);
}
