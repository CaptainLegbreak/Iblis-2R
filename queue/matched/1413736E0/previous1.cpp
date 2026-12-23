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

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Text_1413736E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    __forceinline Text_1413736E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    __forceinline ~Text_1413736E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

struct RequestBody;
struct RequestTarget;
struct RequestSource;
struct RequestContext;
void sub_0000000141375830(RequestSource* pSource, RequestBody* pBody, RequestTarget* pTarget, void* pExtra, bool bFlag, RequestContext* pContext);   // 0x0000000141375830


struct OnceRequest
{
    char unk0x00[0x8];          // 0x00
    RequestSource* pSource;     // 0x08
    char aBody[0x28];           // 0x10 (RequestBody)
    RequestTarget* pTarget;     // 0x38
    bool bStarted;              // 0x40
};

// 0x00000001413736E0
// Starts the request once, with an empty context and the extra argument.
int sub_00000001413736E0(OnceRequest* pRequest, void* pExtra)
{
    if (pRequest->bStarted)
        return 0;
    pRequest->bStarted = true;
    RequestSource* pSource = pRequest->pSource;
    Text_1413736E0 tContext(g_00000001415F6C40, 0);
    sub_0000000141375830(pSource, (RequestBody*)pRequest->aBody, pRequest->pTarget, pExtra, true, (RequestContext*)&tContext);
    return 0;
}
