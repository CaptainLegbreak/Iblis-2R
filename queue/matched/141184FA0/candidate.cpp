// Reports a response to the stored callback: its status code (+0x48) and, when the response has one (flag bit 18),
// its error message; then frees the message copy.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_141184FA0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141184FA0() { pData = aBuffer; nCapacity = (long long)0x800000000000000Full; nSize = 0; aBuffer[0] = 0; }
    ~String_141184FA0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Status_141184FA0
{
    int nCode;                              // 0x00
    String_141184FA0 tMessage;              // 0x08

    explicit Status_141184FA0(int nStatus) : nCode(nStatus) {}
};

struct Text_141184FA0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct ResponseData_141184FA0
{
    char pad00[0x10];
    unsigned int dwFlags;                   // 0x10
    char pad14[0x48 - 0x14];
    int nCode;                              // 0x48
    char pad4C[0xC0 - 0x4C];
    Text_141184FA0* pMessage;               // 0xC0
};
struct Response_141184FA0
{
    void* p00;                              // 0x00
    ResponseData_141184FA0* pData;          // 0x08
};

struct Handler_141184FA0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(Status_141184FA0* pStatus);    // 0x08
};
struct Function_141184FA0
{
    unsigned long long nTag;                // 0x00
    unsigned long long aStorage[4];         // 0x08

    Handler_141184FA0* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_141184FA0*)(nTag & ~1ull) : (Handler_141184FA0*)this;
    }
};
struct Request_141184FA0
{
    void* pVtbl;                            // 0x00
    Function_141184FA0 tCallback;           // 0x08

    void OnResponse(Response_141184FA0* pResponse);
};

// 0x0000000141184FA0
void Request_141184FA0::OnResponse(Response_141184FA0* pResponse)
{
    ResponseData_141184FA0* pData = pResponse->pData;
    Status_141184FA0 tStatus(pData->nCode);
    bool bHasMessage = (pData->dwFlags >> 18) & 1;
    if (bHasMessage)
        ((String_1400357E0*)(&tStatus.tMessage))->assign(pData->pMessage->pText, pData->pMessage->nLength);
    tCallback.Get()->Invoke(&tStatus);
}
