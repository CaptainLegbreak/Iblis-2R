// Logs a failed invite request with its result code, then reports the failure to the request's callback, which the
// request holds inline or, with bit 0 of its first word set, on the heap.
struct Callback_140BF0370
{
    virtual void Slot0();
    virtual void OnResult(const int* pResult, void* pStream, void* pUser);
};

struct Request_140BF0370
{
    char aUser[0x28];                // 0x00
    char aStream[0x28];              // 0x28
    unsigned long long nCallback;    // 0x50
};

struct Lambda_140BF00D0
{
    void* pVtbl;
    Request_140BF0370 tRequest;           // 0x08
};

void sub_0000000140BEE180(Lambda_140BF00D0* pThis, const char* szFormat, void* pMember, void* pStream, int* pCode);   // 0x0000000140BEE180

// 0x0000000140BF0370
void sub_0000000140BF0370(Lambda_140BF00D0* pThis, const int* pResult)
{
    int nResult = *pResult;
    Request_140BF0370* pRequest = &pThis->tRequest;
    sub_0000000140BEE180(pThis, "Failed to send invite to %s to join stream %s", pRequest->aStream, pRequest, (int*)&nResult);
    void* pCallback = &pRequest->nCallback;
    if (*(unsigned char*)pCallback & 1)
        pCallback = (void*)(*(unsigned long long*)pCallback & ~1ULL);
    ((Callback_140BF0370*)pCallback)->OnResult(&nResult, pRequest->aStream, pRequest);
}
