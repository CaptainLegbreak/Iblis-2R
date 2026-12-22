// Takes a login reply: on success it copies the two status strings into the client and turns them into a login state,
// hands the state to the client's connection and, when the login is over, runs and clears the login callback.
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
#pragma function(memcmp)

struct IAllocator_415AEB00
{
    virtual void Unknown00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140C7DED0;
String_140C7DED0* sub_0000000140069E00(String_140C7DED0* pString, const char* pData, unsigned long long nSize);   // 0x0000000140069E00

struct StringView_140C7DED0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_140C7DED0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    int Compare(const StringView_140C7DED0& t) const
    {
        unsigned long long n = t.nSize < nSize ? t.nSize : nSize;
        int r = n ? memcmp(pData, t.pData, n) : 0;
        if (!r)
            r = (int)nSize - (int)t.nSize;
        return r;
    }
    bool operator==(const StringView_140C7DED0& t) const { return Compare(t) == 0; }
};

// The top bit of the capacity is set while the text is in the string's own buffer.
struct String_140C7DED0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[0x10];                     // 0x18

    String_140C7DED0() { nSize = 0; pData = aInline; nCapacity = 15; bInline = 1; aInline[0] = 0; }
    ~String_140C7DED0()
    {
        if (!bInline)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140C7DED0& operator=(const String_140C7DED0& t)
    {
        if (this != &t)
            sub_0000000140069E00(this, t.pData, t.nSize);
        return *this;
    }
    operator StringView_140C7DED0() const { return StringView_140C7DED0(pData, nSize); }
};

struct Status_140C7DED0
{
    String_140C7DED0 tCode;                 // 0x00
    char aUnknown28[8];                     // 0x28
    String_140C7DED0 tReason;               // 0x30

    Status_140C7DED0& operator=(const Status_140C7DED0& t)
    {
        tCode = t.tCode;
        tReason = t.tReason;
        return *this;
    }
};

struct Reply_140C7DED0
{
    int nError;                             // 0x00
    char aUnknown04[0x2C];
    String_140C7DED0 tCode;                 // 0x30
    void* pUnknown58;                       // 0x58
    String_140C7DED0 tReason;               // 0x60
};

struct Result_140C7DED0
{
    int nError;                             // 0x00
    String_140C7DED0 tMessage;              // 0x08
    int nState;                             // 0x30

    Result_140C7DED0(int n) : nError(n), nState(-1) {}
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct FunctionImpl_140C7DED0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Result_140C7DED0* pResult);
};

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_140C7DED0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImpl_140C7DED0* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImpl_140C7DED0*)(nValue & ~1ull) : (FunctionImpl_140C7DED0*)this;
    }
};

struct Function_140C7DED0
{
    Slot_140C7DED0 tSlot;                   // 0x00

    Function_140C7DED0(const Function_140C7DED0& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014008F8C0(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    ~Function_140C7DED0()
    {
        FunctionImpl_140C7DED0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tSlot);
        }
    }
    FunctionImpl_140C7DED0* Get() { return tSlot.Get(); }
    void operator()(const Result_140C7DED0& tResult) { if (Get()) Get()->Invoke(&tResult); }
};

struct Connection_140C7DED0
{
    char aUnknown00[0x508538];
    int nState;                             // 0x508538
};

struct Client_140C7DED0
{
    char aUnknown00[0x60];
    Connection_140C7DED0* pConnection;      // 0x60
    char aUnknown68[0x5A8 - 0x68];
    Status_140C7DED0 tStatus;               // 0x5A8
    char aUnknown600[0x630 - 0x600];
    Function_140C7DED0 tCallback;           // 0x630
    bool bWaiting;                          // 0x658

    int Classify() const
    {
        if ((StringView_140C7DED0)tStatus.tCode == StringView_140C7DED0("403", 3) && (StringView_140C7DED0)tStatus.tReason == StringView_140C7DED0("replication_pending", 19))
            return 2;
        StringView_140C7DED0 tCode = tStatus.tCode;
        if (tCode == StringView_140C7DED0("400", 3))
            return 3;
        if (tCode == StringView_140C7DED0("200", 3))
            return 0;
        return 1;
    }
    void sub_0000000140C7DED0(const Reply_140C7DED0* pReply);
};

// 0x0000000140C7DED0
void Client_140C7DED0::sub_0000000140C7DED0(const Reply_140C7DED0* pReply)
{
    Result_140C7DED0 tResult(pReply->nError);
    if (tResult.nError == 0)
    {
        tStatus = *(const Status_140C7DED0*)&pReply->tCode;
        tResult.nState = Classify();
    }
    pConnection->nState = tResult.nState;
    if ((unsigned int)(tResult.nState - 1) > 1)
    {
        Function_140C7DED0 tCall(tCallback);
        tCall(tResult);
        bWaiting = false;
    }
}
