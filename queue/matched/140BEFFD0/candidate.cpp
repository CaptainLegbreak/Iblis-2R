// Logs a failed moderator request with its result code, then reports the failure to the request's callback, which the
// request holds inline or, with bit 0 of its first word set, on the heap.
struct Callback_140BEFFD0
{
    virtual void Slot0();
    virtual void OnResult(const int* pResult, void* pStream, void* pUser);
};

struct Request_140BEFFD0
{
    char aUser[0x28];                // 0x00
    char aStreamName[0x28];          // 0x28
    char aStream[0x28];              // 0x50
    unsigned long long nCallback;    // 0x78
};

struct Owner_140BEFFD0
{
    void* pVtbl;
    Request_140BEFFD0 tRequest;           // 0x08
};

void sub_0000000140BEE180(Owner_140BEFFD0* pThis, const char* pFormat, void* pStream, void* pUser, const int* pResult);   // 0x0000000140BEE180
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140BEFFD0
void sub_0000000140BEFFD0(Owner_140BEFFD0* pThis, const int* pResult)
{
    int nResult = *pResult;
    Request_140BEFFD0* pRequest = &pThis->tRequest;
    sub_0000000140BEE180(pThis, "Failed to designate %s as the moderator of stream %s", pRequest->aStreamName, pRequest, &nResult);
    void* pCallback = &pRequest->nCallback;
    if (*(unsigned char*)pCallback & 1)
        pCallback = (void*)(*(unsigned long long*)pCallback & ~1ULL);
    ((Callback_140BEFFD0*)pCallback)->OnResult(&nResult, pRequest->aStream, pRequest);
}
