struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength);
    ~String_1400357E0()
    {
        if (!bInline)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}

// An empty hash map of headers.
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct Headers_1412FD930
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18
    Headers_1412FD930()
    {
        nBuckets = 8;
        nSize = 0;
        pBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
    ~Headers_1412FD930()
    {
        sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this));
    }
};

struct Object_141314650
{
    char pad000[0x20];
    bool bReady;                      // 0x20
};
struct Map_1413144C0;
struct Response_1413144C0
{
    void SendHeaders(int nStatus, Map_1413144C0* pHeaders);   // 0x00000001413144C0
};
void sub_00000001413147B0(Object_141314650* pThis, const char* pText, unsigned long long nLength);   // 0x00000001413147B0

// Answers the request with status 200 and the text "Ok".
// 0x00000001412FD930
void sub_00000001412FD930(void* pUnusedA, void* pUnusedB, Object_141314650** ppResponse)
{
    Object_141314650* pResponse = *ppResponse;
    String_1400357E0 tText("Ok", 2);
    if (!pResponse->bReady)
    {
        Headers_1412FD930 tHeaders;
        reinterpret_cast<Response_1413144C0*>(pResponse)->SendHeaders(200, reinterpret_cast<Map_1413144C0*>(&tHeaders));
    }
    sub_00000001413147B0(pResponse, tText.pData, tText.nSize);
}
