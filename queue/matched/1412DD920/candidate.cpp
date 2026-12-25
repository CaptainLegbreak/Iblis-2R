// A JSON value (the old jsoncpp layout: value, type byte, comments).
struct JsonValue_1412DD920
{
    unsigned long long nValue;              // 0x00
    unsigned char nType;                    // 0x08  4: string
    unsigned char nAllocated;               // 0x09
    unsigned short nPad0A;
    unsigned int nPad0C;
    void* pComments;                        // 0x10

    JsonValue_1412DD920(const JsonValue_1412DD920& tOther);   // 0x00000001414A80F0
    ~JsonValue_1412DD920();                 // 0x00000001414A83A0
    const JsonValue_1412DD920& operator[](const char* szKey) const;   // 0x00000001414A8EB0
};

union Status_1412DD920
{
    struct
    {
        int nCode;
        int nCategory;
    };
    unsigned long long nValue;
};

struct Listener_1412DD920
{
    virtual void Slot0();
    virtual void OnFailed(unsigned long long nRequest, Status_1412DD920 tStatus, const char* szMessage);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnLocales(unsigned long long nRequest, const char* szLocale, const char* szAssetLocale);   // 0x20
};

struct Client_1412DD920
{
    char pad0[0x20];
    Listener_1412DD920* pListener;          // 0x20  (an object whose vtable is at +0x20)
    char pad28[0x58 - 0x28];
    bool bBusy;                             // 0x58
};

struct Request_1412DD920
{
    char pad0[8];
    Client_1412DD920* pClient;              // 0x08
    unsigned long long nRequest;            // 0x10

    void OnResponse(const Status_1412DD920* pStatus, const JsonValue_1412DD920& tRoot);
    __forceinline void ReadLocales(const JsonValue_1412DD920& tRoot);
};

// Handles the locale reply: passes on a failure, else both locales when they are strings, else a parse failure (9, 10).
// 0x00000001412DD920
void Request_1412DD920::OnResponse(const Status_1412DD920* pStatus, const JsonValue_1412DD920& tRoot)
{
    Status_1412DD920 tStatus = *pStatus;
    pClient->bBusy = false;
    if (tStatus.nValue)
    {
        reinterpret_cast<Listener_1412DD920*>(&pClient->pListener)->OnFailed(nRequest, tStatus, "[INTERNAL] Failed agent request");
        return;
    }
    ReadLocales(tRoot);
}

void Request_1412DD920::ReadLocales(const JsonValue_1412DD920& tRoot)
{
    JsonValue_1412DD920 tLocale(tRoot["selected_locale"]);
    JsonValue_1412DD920 tAssetLocale(tRoot["selected_asset_locale"]);
    if (tLocale.nType == 4 && tAssetLocale.nType == 4)
    {
        reinterpret_cast<Listener_1412DD920*>(&pClient->pListener)->OnLocales(nRequest, reinterpret_cast<const char*>(tLocale.nValue), reinterpret_cast<const char*>(tAssetLocale.nValue));
    }
    else
    {
        Status_1412DD920 tParse;
        tParse.nValue = 0xA00000009ull;   // code 9, category 10
        reinterpret_cast<Listener_1412DD920*>(&pClient->pListener)->OnFailed(nRequest, tParse, "[INTERNAL] Invalid JSON format");
    }
}
