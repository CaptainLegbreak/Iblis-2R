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

void sub_0000000141375830(RequestSource* pSource, RequestBody* pBody, RequestTarget* pTarget, void* pExtra, bool bFlag, RequestContext* pContext);   // 0x0000000141375830

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// Blizzard's string as a request context: text, length, capacity (top bit: the text is in the local buffer), buffer.
struct Text_141373850
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    template <unsigned long long N> Text_141373850(const char (&szText)[N])
    {
        sub_000000014005CDA0((String_140035890*)this, szText, N - 1);
    }
    ~Text_141373850()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// Starts the request once with the context "disconnect".
// 0x0000000141373850
void sub_0000000141373850(OnceRequest* pRequest)
{
    if (pRequest->bStarted)
        return;
    pRequest->bStarted = true;
    RequestSource* pSource = pRequest->pSource;
    Text_141373850 tContext("disconnect");
    sub_0000000141375830(pSource, (RequestBody*)pRequest->aBody, pRequest->pTarget, nullptr, false, (RequestContext*)&tContext);
}
