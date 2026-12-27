union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct Time_140BF3290
{
    long long nNanoseconds;                 // 0x00
};
inline long long operator-(Time_140BF3290 tLeft, Time_140BF3290 tRight) { return tLeft.nNanoseconds - tRight.nNanoseconds; }

// Inlined across files (LTCG).
inline Time_140BF3290 TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    Time_140BF3290 tNow = { (long long)(nWhole * 1000000000 + nPart * 1000000000 / nFrequency) };
    return tNow;
}

struct Request_1404794F0
{
    int nKind;                              // 0x00
    void* n08;                              // 0x08
    unsigned long long n10;                 // 0x10

    Request_1404794F0() : nKind(0), n08(nullptr), n10(0) {}
};

struct Result_140BF3290
{
    char _unk0x00[0x10];
    long long nDetail;                      // 0x10
    const char* szMessage;                  // 0x18
    char _unk0x20[8];
    int nCode;                              // 0x28

    void SetError(long long nNewDetail, const char* szNewMessage)
    {
        nDetail = nNewDetail;
        szMessage = szNewMessage;
    }
};

struct ICallback_140BF3290
{
    virtual void Destroy();                 // 0x00
    virtual void Invoke(Result_140BF3290** ppResult); // 0x08
};

// A callback kept in place, or on the heap when the low bit is set.
struct CallbackSlot_140BF3290
{
    unsigned long long nTagged;             // 0x00

    bool OnHeap() const { return (nTagged & 1) != 0; }
    ICallback_140BF3290* Get()
    {
        return OnHeap() ? (ICallback_140BF3290*)(nTagged & ~1ULL) : (ICallback_140BF3290*)this;
    }
};

struct Callback_140BF3290
{
    char _unk0x00[0x18];
    CallbackSlot_140BF3290 tSlot;           // 0x18
};

struct Task_140BF3290
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Update(void* pConnection, void* pArg); // 0x18
    virtual bool IsWaiting();               // 0x20

    Callback_140BF3290* pCallback;          // 0x08
    char _unk0x10[8];
    int nState;                             // 0x18
    long long nTimeout;                     // 0x20
    Time_140BF3290 nLastTime;               // 0x28
    char _unk0x30[0x10];
    Result_140BF3290* pResult;              // 0x40
    bool bCheckConnection;                  // 0x48
};

int sub_0000000140BA7E90(void* pThis, int nValue, Request_1404794F0* pRequest);   // 0x0000000140BA7E90

inline void Notify(Task_140BF3290* pTask)
{
    if (pTask->pCallback)
    {
        CallbackSlot_140BF3290& tSlot = pTask->pCallback->tSlot;
        if (tSlot.Get())
        {
            Result_140BF3290* pResult = pTask->pResult;
            tSlot.Get()->Invoke(&pResult);
        }
    }
}

// Runs one step of an online task: stops it when the connection reports an error or the wait takes
// too long, and calls the callback once it is done. True when the task is done.
// 0x0000000140BF3290
bool sub_0000000140BF3290(Task_140BF3290* pTask, void* pConnection, void* pArg)
{
    if (pTask->bCheckConnection)
    {
        Request_1404794F0 tRequest;
        if (sub_0000000140BA7E90(pConnection, 1, &tRequest) != 1)
        {
            pTask->pResult->nCode = tRequest.nKind;
            pTask->pResult->nDetail = (long long)tRequest.n08;
            pTask->nState = 3;
        }
    }
    if (pTask->nState != 3)
        pTask->Update(pConnection, pArg);
    if (pTask->nState != 3)
    {
        const Time_140BF3290 nNow = TIME_GetNanoseconds();
        if (pTask->IsWaiting())
        {
            if (nNow - pTask->nLastTime > pTask->nTimeout)
            {
                pTask->pResult->nDetail = 666;
                pTask->pResult->szMessage = "Generic timeout error.";
                pTask->pResult->nCode = 1;
                pTask->nState = 3;
            }
        }
        else
        {
            pTask->nLastTime = nNow;
        }
    }
    if (pTask->nState == 3)
        Notify(pTask);
    return pTask->nState == 3;
}
