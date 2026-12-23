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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct String_1412097E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_1412097E0() { pData = aBuffer; nCapacity = (long long)0x800000000000000Full; nSize = 0; aBuffer[0] = 0; }
    ~String_1412097E0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Status_1412097E0
{
    int nCode;                              // 0x00
    String_1412097E0 tMessage;              // 0x08

    explicit Status_1412097E0(int nStatus) : nCode(nStatus) {}
};

struct Text_1412097E0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct ResponseData_1412097E0
{
    char pad00[0x10];
    unsigned int dwFlags;                   // 0x10
    char pad14[0x48 - 0x14];
    int nCode;                              // 0x48
    char pad4C[0xC0 - 0x4C];
    Text_1412097E0* pMessage;               // 0xC0
};
struct Response_1412097E0
{
    void* p00;                              // 0x00
    ResponseData_1412097E0* pData;          // 0x08
};

struct Handler_1412097E0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(Status_1412097E0* pStatus);    // 0x08
};
struct Function_1412097E0
{
    unsigned long long nTag;                // 0x00
    unsigned long long aStorage[4];         // 0x08

    Handler_1412097E0* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_1412097E0*)(nTag & ~1ull) : (Handler_1412097E0*)this;
    }
};
struct Request_1412097E0
{
    void* pVtbl;                            // 0x00
    Function_1412097E0 tCallback;           // 0x08

    void OnResponse(Response_1412097E0* pResponse);
};

// 0x00000001412097E0
void Request_1412097E0::OnResponse(Response_1412097E0* pResponse)
{
    ResponseData_1412097E0* pData = pResponse->pData;
    Status_1412097E0 tStatus(pData->nCode);
    bool bHasMessage = (pData->dwFlags >> 18) & 1;
    if (bHasMessage)
        ((String_140035890*)(&tStatus.tMessage))->assign(pData->pMessage->pText, pData->pMessage->nLength);
    tCallback.Get()->Invoke(&tStatus);
}
