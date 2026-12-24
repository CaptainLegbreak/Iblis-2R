// iblis: std:c++17
// A JSON value (the old jsoncpp layout: value, type byte, comments).
struct JsonValue_1412DD920
{
    enum ValueType { kNull };
    unsigned long long nValue;              // 0x00
    unsigned char nType;                    // 0x08
    unsigned char nAllocated;               // 0x09
    unsigned short nPad0A;
    unsigned int nPad0C;
    void* pComments;                        // 0x10

    JsonValue_1412DD920(ValueType type);    // 0x00000001414A7FC0
    ~JsonValue_1412DD920();                 // 0x00000001414A83A0
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

union Status_1412DD730
{
    struct
    {
        int nCode;
        int nCategory;
    };
    unsigned long long nValue;
};

struct FunctionImpl_1412DD730
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Status_1412DD730* pStatus, const JsonValue_1412DD920& tRoot);   // 0x08
};

// A callable kept in place, or on the heap when the low bit is set.
struct Payload_1412F4B00
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;
        void* apInline[5];
    };

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0

    void operator()(Status_1412DD730 tStatus, const JsonValue_1412DD920& tRoot) { Get()->Invoke(&tStatus, tRoot); }

    FunctionImpl_1412DD730* Get()
    {
        return bHeap ? (FunctionImpl_1412DD730*)(nTagged & ~1ull) : (FunctionImpl_1412DD730*)this;
    }
};

struct Text_1412DD730
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    void* apBuffer[2];
};

// Load options: a body when set.
struct Options_1412DA410
{
    Text_1412DD730 tBody;                   // 0x00
    bool bSet;                              // 0x28

    Options_1412DA410(const Options_1412DA410& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            sub_000000014005CDB0((String_1400357E0*)&tBody, tOther.tBody.pData, tOther.tBody.nSize);
    }
};

struct Loader_1412DA410
{
    void sub_00000001412DB0E0(String_1400357E0* pPath, Options_1412DA410* pOptions, bool bFlag, Payload_1412F4B00* pCallback);   // 0x00000001412DB0E0
};

struct Request_1412DD730
{
    char aPad00[8];
    Loader_1412DA410* pLoader;              // 0x08
    Text_1412DD730 tPath;                   // 0x10
    Options_1412DA410 tOptions;             // 0x38
    Payload_1412F4B00 tCallback;            // 0x68

    void OnReady(const Status_1412DD730* pStatus);
};

// Starts the request once the client is ready, or hands the failure to the request's callback.
// 0x00000001412DD730
void Request_1412DD730::OnReady(const Status_1412DD730* pStatus)
{
    unsigned long long nStatus = pStatus->nValue;
    Payload_1412F4B00& tFunction = tCallback;
    if (!nStatus)
    {
        pLoader->sub_00000001412DB0E0((String_1400357E0*)&tPath, &Options_1412DA410(tOptions), false, &Payload_1412F4B00(tFunction));
    }
    else
    {
        JsonValue_1412DD920 tRoot(JsonValue_1412DD920::kNull);
        tFunction((Status_1412DD730&)nStatus, tRoot);
    }
}
