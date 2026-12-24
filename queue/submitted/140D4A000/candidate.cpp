struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct MessageOptions_140D4BA40
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141A87F18))->free(pBuffer);
    }
};
void sub_0000000140656520(const char* pszText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

__forceinline void ShowMessage_140D4A000(const StringView_1401EB9D0& tText)
{
    MessageOptions_140D4BA40 tOptions;
    StringView_1401EB9D0 tKey = { "strOk", 5 };
    void* const pButton = sub_00000001404C3C50(&tKey);
    tKey = tText;
    const char* const pszText = (const char*)sub_00000001404C3C50(&tKey);
    sub_0000000140656520(pszText, pButton, &tOptions);
}

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
bool sub_0000000140C22830(void* pThis, int nState);   // 0x0000000140C22830
// iblis: differs this caller also sets edx to 1, an argument the body never reads
struct Account_140D4C5F0
{
    unsigned char bOnline : 1;              // 0x00
    char unk0x01[0xA7];
};
extern Account_140D4C5F0 g_0000000141E29C80[4];   // 0x0000000141E29C80
// iblis: differs the array has one record of 0xA8 bytes per player
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct NameResult_140D4A000
{
    char pad000[8];
    unsigned char nKind;                    // 0x008
    char pad009[0x428 - 9];
    bool bHandled;                          // 0x428
    bool bInvalid;                          // 0x429
};

// The result as it is handed over: a one-member handle by value. A plain pointer gives one other register.
struct ResultRef_140D4A000
{
    const NameResult_140D4A000* p;
};

// Shows the message for a failed online request while the player waits in that state: an internal error, a name with
// characters that aren't allowed, or a network error.
// 0x0000000140D4A000
void sub_0000000140D4A000(ResultRef_140D4A000 tResult)
{
    const NameResult_140D4A000* const pResult = tResult.p;
    if (!sub_0000000140C22830((char*)sub_0000000140C062C0() + 0x545490, 1))
        return;
    if (!g_0000000141E29C80[(unsigned int)g_PlayerIndex].bOnline)
        return;
    if (pResult->nKind == 2)
        ShowMessage_140D4A000({ "OnlineInternalError", 0x13 });
    else if (pResult->nKind == 1)
    {
        if (pResult->bInvalid)
            ShowMessage_140D4A000({ "OnlineInvalidCharacterName", 0x1A });
        else if (!pResult->bHandled)
            ShowMessage_140D4A000({ "OnlineNetworkError", 0x12 });
    }
}
