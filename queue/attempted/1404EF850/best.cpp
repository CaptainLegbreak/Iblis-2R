#include <initializer_list>
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall inet_pton(int Family, const char* pszAddrString, void* pAddrBuf);

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Reference_140517F90
{
    void* pObject;                          // 0x00
};
struct Value_140517F90
{
    int nFirst;                             // 0x00
    Reference_140517F90 tSecond;            // 0x08
};
struct Node_140517F90;
struct Map_140517F90
{
    unsigned long long nBucketCount;        // 0x00
    Node_140517F90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Value_140517F90* sub_0000000140517F90(const unsigned long long& nKeyRef);   // 0x0000000140517F90
};

struct Sender_1404EF850
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void Send(int nChannel, std::initializer_list<unsigned short> tCodes);   // +0x28
    char pad008[0x20030];
    int bOffline;                           // 0x20038
};

struct Connection_1404EF850
{
    char pad000[0x14];
    int nState;                             // 0x14
    void* pPending;                         // 0x18
    void* pSocket;                          // 0x20
    char pad028[0x10];
    unsigned long long nNextRequest;        // 0x38
    Map_140517F90 tRequests;                // 0x40
};

struct ConnectionFields_1404EF850
{
    char pad000[0x50];
    void* pBusy;                            // 0x50
    char pad058[0x2F0 - 0x58];
    bool bClosing;                          // 0x2F0
    char pad2F1[0x20328 - 0x2F1];
    Sender_1404EF850* pSender;              // 0x20328
};

// 0x00000001404EF850
void sub_00000001404EF850(Connection_1404EF850* pThis, const char** ppHost)
{
    int nState = pThis->nState;
    if (nState == 1)
        return;
    if (nState == 3) {
        if (pThis->pPending)
            return;
    } else if (nState == 2) {
        if (pThis->pSocket)
            return;
    }
    ConnectionFields_1404EF850* pFields = (ConnectionFields_1404EF850*)pThis;
    if (pFields->bClosing || pFields->pBusy)
        return;
    Sender_1404EF850* pSender = pFields->pSender;
    if (pSender->bOffline) {
        pThis->nState = 1;
        pSender->Send(0, { (unsigned short)0xAF });
        return;
    }
    pThis->nState = 2;
    unsigned int nAddress = 0;
    inet_pton(2, *ppHost, &nAddress);
    unsigned long long nRequest = pThis->nNextRequest++;
    unsigned long long nNow = TIME_GetNanoseconds();
    Value_140517F90 tValue;
    tValue.nFirst = 1;
    tValue.tSecond.pObject = (void*)nNow;
    *pThis->tRequests.sub_0000000140517F90(nRequest) = tValue;
}
