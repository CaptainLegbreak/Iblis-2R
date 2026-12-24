typedef void (*Callback_141066850)(void* pTarget, void* pFirst, void* pSecond, int nValue, void* pThird, void* pFourth);

struct Request_141066850
{
    char _pad00[0x08];
    Callback_141066850 pfnCallback; // 0x08
    char tFourth[0x28];             // 0x10
    char tThird[0x28];              // 0x38
    int nValue;                     // 0x60
    char _pad64[0x04];
    char tSecond[0x28];             // 0x68
    char tFirst[0x28];              // 0x90
    void* pTarget;                  // 0xB8
};

// 0x0000000141066850
void sub_0000000141066850(Request_141066850* pRequest)
{
    pRequest->pfnCallback(pRequest->pTarget, pRequest->tFirst, pRequest->tSecond, pRequest->nValue, pRequest->tThird, pRequest->tFourth);
}
