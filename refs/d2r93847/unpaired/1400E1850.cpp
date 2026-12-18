// 0x00000001400E1850  (D2R-only)
// The "Item Tooltip Hotkey Appender" setting: a function-local static setting object, constructed once from its name and a
// blz::function callback built by hand in its storage (as in 0x14030B900), then given its default and registered on
// every call. The callback is passed by address because the constructor takes it by value.
using Size = unsigned long long;

struct D2SettingCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

void* sub_00000001400DC1F0(D2SettingCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001400DC1F0
extern const void* const g_0000000141CC4EE0[];   // 0x0000000141CC4EE0
extern "C" unsigned long _tls_index;   // 0x00000001435B44C8

struct D2BoolSetting
{
    D2BoolSetting(const char* szName, D2SettingCallback* pCallback);   // 0x00000001400DBB50
    ~D2BoolSetting();   // 0x00000001400DBDA0

    unsigned char aData[0x168];
};

void sub_0000000140D2EF30(D2BoolSetting* pSetting, int bDefault);   // 0x0000000140D2EF30
void sub_0000000140D2ED90(D2BoolSetting* pSetting, int nArg, int bArg);   // 0x0000000140D2ED90

static __forceinline D2SettingCallback* BuildSettingCallback(D2SettingCallback* pCallback)
{
    pCallback->nTaggedObject = 1;
    void** pFunctor = static_cast<void**>(sub_00000001400DC1F0(pCallback, 8, 8, true));
    pFunctor[0] = const_cast<void**>(g_0000000141CC4EE0);
    return pCallback;
}

// 0x00000001400E1850
D2BoolSetting* sub_00000001400E1850()
{
    D2SettingCallback tCallback;
    static D2BoolSetting tSetting("Item Tooltip Hotkey Appender", BuildSettingCallback(&tCallback));
    sub_0000000140D2EF30(&tSetting, 1);
    sub_0000000140D2ED90(&tSetting, 0, 1);
    return &tSetting;
}
