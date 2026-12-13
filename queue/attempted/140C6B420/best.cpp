struct Error_140C6B420
{
    int nCode;
};

struct Request_140C6B420;

class Callback_140C6B420
{
public:
    virtual void Slot0();
    virtual void OnFailure(Error_140C6B420* pError, void* pStream, Request_140C6B420* pRequest);
};

struct TaggedCallback_140C6B420
{
    unsigned __int64 nValue;   // low bit set when a callback is attached

    bool IsSet() const { return (*(const unsigned char*)&nValue & 1) != 0; }
    Callback_140C6B420* Get() const { return (Callback_140C6B420*)(nValue & ~1ull); }
};

struct Request_140C6B420
{
    char tUser[0x28];          // +0x00
    char tStream[0x28];        // +0x28
    char tResult[0x28];        // +0x50
    TaggedCallback_140C6B420 tCallback;   // +0x78
};

struct Owner_140C6B420
{
    void* pVtable;
    Request_140C6B420 tRequest;   // +0x08

    void sub_0000000140C695D0(const char* szFormat, void* pFirst, void* pSecond, Error_140C6B420* pError);   // 0x0000000140C695D0
    void OnFailed(const Error_140C6B420& error);
};

// 0x0000000140C6B420
void Owner_140C6B420::OnFailed(const Error_140C6B420& error)
{
    Error_140C6B420 tError = error;
    Request_140C6B420* pRequest = &tRequest;
    sub_0000000140C695D0("Failed to designate %s as the moderator of stream %s", pRequest->tStream, pRequest, &tError);
    if (pRequest->tCallback.IsSet())
    {
        pRequest->tCallback.Get()->OnFailure(&tError, pRequest->tResult, pRequest);
    }
}
