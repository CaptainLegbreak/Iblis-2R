// Logs a failed invite request with its result code, then reports the failure to the request's callback, which the
// request holds inline or, with bit 0 of its first word set, on the heap.
struct Callback_140C6B7C0
{
    virtual void Slot0();
    virtual void OnResult(const int* pResult, void* pStream, void* pUser);
};

struct Request_140C6B7C0
{
    char aUser[0x28];                // 0x00
    char aStream[0x28];              // 0x28
    unsigned long long nCallback;    // 0x50
};

struct Lambda_140C6B520
{
    void* pVtbl;
    Request_140C6B7C0 tRequest;           // 0x08
};

void sub_0000000140C695D0(Lambda_140C6B520* pThis, const char* szFormat, void* pMember, void* pStream, int* pCode);   // 0x0000000140C695D0

// 0x0000000140C6B7C0
void sub_0000000140C6B7C0(Lambda_140C6B520* pThis, const int* pResult)
{
    int nResult = *pResult;
    Request_140C6B7C0* pRequest = &pThis->tRequest;
    sub_0000000140C695D0(pThis, "Failed to send invite to %s to join stream %s", pRequest->aStream, pRequest, (int*)&nResult);
    void* pCallback = &pRequest->nCallback;
    if (*(unsigned char*)pCallback & 1)
        pCallback = (void*)(*(unsigned long long*)pCallback & ~1ULL);
    ((Callback_140C6B7C0*)pCallback)->OnResult(&nResult, pRequest->aStream, pRequest);
}
