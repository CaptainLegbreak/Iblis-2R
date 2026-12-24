// Starts the request once: marks it started and hands its parts and the given context to the worker.

struct RequestBody;
struct RequestTarget;
struct RequestSource;
struct RequestContext;

struct OnceRequest
{
    char unk0x00[0x8];          // 0x00
    RequestSource* pSource;     // 0x08
    char aBody[0x28];           // 0x10 (RequestBody)
    RequestTarget* pTarget;     // 0x38
    bool bStarted;              // 0x40
};

void sub_00000001412E6BC0(RequestSource* pSource, RequestBody* pBody, RequestTarget* pTarget, void* pExtra, bool bFlag, RequestContext* pContext);   // 0x00000001412E6BC0

// 0x00000001412E4C50
void sub_00000001412E4C50(OnceRequest* pRequest, RequestContext* pContext)
{
    if (pRequest->bStarted)
    {
        return;
    }

    pRequest->bStarted = true;
    sub_00000001412E6BC0(pRequest->pSource, (RequestBody*)pRequest->aBody, pRequest->pTarget, nullptr, false, pContext);
}
