// A JSON value (the old jsoncpp layout: value, type byte, comments).
struct JsonValue_14136C180
{
    union
    {
        const char* pString;
        unsigned long long nValue;
    };                                      // 0x00
    unsigned char nType;                    // 0x08  4: string
    unsigned char nAllocated;               // 0x09
    unsigned short nPad0A;
    unsigned int nPad0C;
    void* pComments;                        // 0x10

    JsonValue_14136C180(const JsonValue_14136C180& tOther);   // 0x0000000141536730
    ~JsonValue_14136C180();                 // 0x00000001415369E0
    const JsonValue_14136C180& operator[](const char* szKey) const;   // 0x00000001415374F0
};

union Status_14136C180
{
    struct
    {
        int nCode;
        int nCategory;
    };
    unsigned long long nValue;
};

struct Listener_14136C180
{
    virtual void Slot0();
    virtual void OnFailed(unsigned long long nRequest, Status_14136C180 tStatus, const char* szMessage);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnLocales(unsigned long long nRequest, const char* szLocale, const char* szAssetLocale);   // 0x20
};

struct Client_14136C180
{
    char pad0[0x20];
    Listener_14136C180* pListener;          // 0x20  (an object whose vtable is at +0x20)
    char pad28[0x50 - 0x28];
    bool bBusy;                             // 0x50
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Request_14136C180
{
    char pad0[8];
    Client_14136C180* pClient;              // 0x08
    unsigned long long nRequest;            // 0x10

    void OnResponse(const Status_14136C180* pStatus, const JsonValue_14136C180& tRoot);
    __forceinline void ReadLocales(const JsonValue_14136C180& tRoot);
};

// Handles the locale reply: passes on a failure, else both locales when they are strings, else a parse failure (9, 10).
// 0x000000014136C180
void Request_14136C180::OnResponse(const Status_14136C180* pStatus, const JsonValue_14136C180& tRoot)
{
    Status_14136C180 tStatus = *pStatus;
    pClient->bBusy = false;
    if (tStatus.nValue)
    {
        reinterpret_cast<Listener_14136C180*>(&pClient->pListener)->OnFailed(nRequest, tStatus, g_00000001415F6C40);
        return;
    }
    ReadLocales(tRoot);
}

void Request_14136C180::ReadLocales(const JsonValue_14136C180& tRoot)
{
    JsonValue_14136C180 tLocale(tRoot["selected_locale"]);
    JsonValue_14136C180 tAssetLocale(tRoot["selected_asset_locale"]);
    if (tLocale.nType == 4 && tAssetLocale.nType == 4)
    {
        reinterpret_cast<Listener_14136C180*>(&pClient->pListener)->OnLocales(nRequest, tLocale.pString, tAssetLocale.pString);
    }
    else
    {
        Status_14136C180 tParse;
        tParse.nValue = 0xA00000009ull;   // code 9, category 10
        reinterpret_cast<Listener_14136C180*>(&pClient->pListener)->OnFailed(nRequest, tParse, g_00000001415F6C40);
    }
}
