// Records an error on a session: cancels the pending request if one is running, marks the session failed with the
// error and logs "Error %lu: %s|account=...|game account=..." with the session's two account pairs.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_0000000140BC1560
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x10];   // 0x18

    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

void sub_0000000140BCE050(const char* szText);   // 0x0000000140BCE050

char* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Format: "Error %lu: %s|account=%lu:%lu|game account=%lu:%lu\n"
extern const char g_0000000141792240[];   // 0x0000000141792240

struct Request_140C7B740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Cancel(void* pHandle);         // 0x28
};

struct Session_140C7B740
{
    char unk0x00[0x18];
    int nState;                                 // 0x18
    unsigned long long nError;                  // 0x20
    unsigned long long nAccountHigh;            // 0x28
    unsigned long long nAccountLow;             // 0x30
    unsigned long long nGameAccountHigh;        // 0x38
    unsigned long long nGameAccountLow;         // 0x40
};

// 0x0000000140C7B740
void sub_0000000140C7B740(Session_140C7B740* pSession, unsigned long long nError, const char* szText)
{
    char* pRegistry = sub_0000000140C062C0();
    if (pRegistry[0x557358])
    {
        (*reinterpret_cast<Request_140C7B740**>(pRegistry + 0x557320))->Cancel(*reinterpret_cast<void**>(pRegistry + 0x557350));
        if (pRegistry[0x557358])
            pRegistry[0x557358] = 0;
    }
    pSession->nState = 2;
    pSession->nError = nError;
    sub_0000000140BCE050(String_0000000140BC1560(g_0000000141792240, nError, szText, pSession->nAccountHigh, pSession->nAccountLow,
        pSession->nGameAccountHigh, pSession->nGameAccountLow).pData);
}
