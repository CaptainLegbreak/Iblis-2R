// The leaderboards' numbers have come: tells the waiting callback. A failed request is logged and passed on with its error.
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141718220[];   // 0x0000000141718220
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct String_140BA6970
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_140BA6970()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    __forceinline ~String_140BA6970()
    {
        if ((long long)nCapacity >= 0)
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// A repeated field.
struct Items_140BA6970
{
    void* pItems;                           // 0x00
    int nItems;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline Items_140BA6970() : pItems(nullptr), nItems(0), nAllocated(0), nTotal(0) {}
    __forceinline ~Items_140BA6970() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};
// The reply with the leaderboards' numbers, a generated message.
struct Reply_140BA6970
{
    const void* pVtbl;                      // 0x00
    String_140BA6970 tUnknownFields;        // 0x08
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    Items_140BA6970 tItems;                 // 0x38

    __forceinline Reply_140BA6970() : pVtbl(g_0000000141718220)
    {
        nHasBits = 0;
        nCachedSize = 0;
    }
    __forceinline ~Reply_140BA6970() { pVtbl = g_0000000141718220; }
};
struct FunctionImplBase_140BA6970
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual void Invoke(const unsigned long long& nError, const char* const& szMessage, const Reply_140BA6970& tReply) = 0;
};
// A type-erased callable: bit 0 set means the slot holds a heap pointer; clear means the object lives in the slot.
struct Function_140BA6970
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    __forceinline FunctionImplBase_140BA6970* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_140BA6970*)(nValue & ~1ull) : (FunctionImplBase_140BA6970*)this;
    }
    __forceinline void Call(unsigned long long nError, const char* szMessage, Reply_140BA6970&& tReply)
    {
        Get()->Invoke(nError, szMessage, tReply);
    }
    __forceinline void operator()(const unsigned long long& nError, const char* const& szMessage, const Reply_140BA6970& tReply)
    {
        Get()->Invoke(nError, szMessage, tReply);
    }
};
struct Status_140BA6970
{
    unsigned int nError;                    // 0x00
    unsigned int nDetail;                   // 0x04
};
struct Request_140BA6970
{
    Function_140BA6970 tCallback;           // 0x00

    __forceinline void Fail(unsigned long long nError, const char* szMessage)
    {
        sub_0000000140B57020("s_ErrorCat", 4, "<>", 0, "OnLeaderboardFailure error: %lld, message: %s", nError, szMessage);
        Reply_140BA6970 tReply; tCallback.Call(nError, szMessage, (Reply_140BA6970&&)tReply);
    }
    __forceinline void OnReply(const Status_140BA6970& tStatus, const Reply_140BA6970& tReply)
    {
        const Status_140BA6970 tCopy = tStatus; const unsigned int nError = tCopy.nError; const unsigned int nDetail = tCopy.nDetail;
        if (nError == 0 && nDetail == 0)
        {
            tCallback(0, nullptr, tReply);
            return;
        }
        Fail((unsigned long long)nError << 32 | nDetail, "Failed to get leaderboard Ids");
    }
};
// 0x0000000140BA6970
void sub_0000000140BA6970(void* pThis, const Status_140BA6970* pStatus, const Reply_140BA6970* pReply)
{
    Request_140BA6970* const pRequest = (Request_140BA6970*)((char*)pThis + 8);
    pRequest->OnReply(*pStatus, *pReply);
}
