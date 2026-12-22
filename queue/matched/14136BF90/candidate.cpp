// iblis: std:c++17
// A JSON value (the old jsoncpp layout: value, type byte, comments).
struct JsonValue_14136C180
{
    enum ValueType { kNull };
    unsigned long long nValue;              // 0x00
    unsigned char nType;                    // 0x08
    unsigned char nAllocated;               // 0x09
    unsigned short nPad0A;
    unsigned int nPad0C;
    void* pComments;                        // 0x10

    JsonValue_14136C180(ValueType type);    // 0x0000000141536600
    ~JsonValue_14136C180();                 // 0x00000001415369E0
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

union Status_14136BF90
{
    struct
    {
        int nCode;
        int nCategory;
    };
    unsigned long long nValue;
};

struct FunctionImpl_14136BF90
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Status_14136BF90* pStatus, const JsonValue_14136C180& tRoot);   // 0x08
};

// A callable kept in place, or on the heap when the low bit is set.
struct Payload_1413832F0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;
        void* apInline[5];
    };

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

    void operator()(Status_14136BF90 tStatus, const JsonValue_14136C180& tRoot) { Get()->Invoke(&tStatus, tRoot); }

    FunctionImpl_14136BF90* Get()
    {
        return bHeap ? (FunctionImpl_14136BF90*)(nTagged & ~1ull) : (FunctionImpl_14136BF90*)this;
    }
};

struct Text_14136BF90
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    void* apBuffer[2];
};

// Load options: a body when set.
struct Options_1413692B0
{
    Text_14136BF90 tBody;                   // 0x00
    bool bSet;                              // 0x28

    Options_1413692B0(const Options_1413692B0& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            sub_000000014005CDA0((String_140035890*)&tBody, tOther.tBody.pData, tOther.tBody.nSize);
    }
};

struct Loader_1413692B0
{
    void sub_0000000141369AB0(String_140035890* pPath, Options_1413692B0* pOptions, bool bFlag, Payload_1413832F0* pCallback);   // 0x0000000141369AB0
};

struct Request_14136BF90
{
    char aPad00[8];
    Loader_1413692B0* pLoader;              // 0x08
    Text_14136BF90 tPath;                   // 0x10
    Options_1413692B0 tOptions;             // 0x38
    Payload_1413832F0 tCallback;            // 0x68

    void OnReady(const Status_14136BF90* pStatus);
};

// Starts the request once the client is ready, or hands the failure to the request's callback.
// 0x000000014136BF90
void Request_14136BF90::OnReady(const Status_14136BF90* pStatus)
{
    unsigned long long nStatus = pStatus->nValue;
    Payload_1413832F0& tFunction = tCallback;
    if (!nStatus)
    {
        pLoader->sub_0000000141369AB0((String_140035890*)&tPath, &Options_1413692B0(tOptions), false, &Payload_1413832F0(tFunction));
    }
    else
    {
        JsonValue_14136C180 tRoot(JsonValue_14136C180::kNull);
        tFunction((Status_14136BF90&)nStatus, tRoot);
    }
}
