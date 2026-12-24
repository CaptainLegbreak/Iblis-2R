// When the range is not empty and the feature is on, formats the value as a decimal string and passes it to a Steam
// interface (slot 7), then commits (slot 10); the interface comes from the Steam module context, or the static one
// when Steam is not loaded.
struct ISteam_140748070
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Set(const char* szValue);
    virtual void Slot8();
    virtual void Slot9();
    virtual void Commit();
};

struct Context_140748070
{
    ISteam_140748070* pInterface;
};

struct sub_0000000140746EF0_Client
{
    char unk0x00[0x80];
    Context_140748070* (*pRelease)(void* pContextData);              // +0x80
};
// iblis: differs the +0x80 entry returns the initialised context here
typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

extern char g_0000000141C43D58[];   // 0x0000000141C43D58
extern Context_140748070 g_0000000141C43D68;   // 0x0000000141C43D68

struct Settings_140748070
{
    char unk0x00[8];
    bool bEnabled;                          // 0x08
};
extern Settings_140748070* g_0000000141D3A9F8;   // 0x0000000141D3A9F8

int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0

inline Context_140748070* GetContext_140748070()
{
    if (g_0000000141E51BB0)
    {
        Context_140748070* (*pInit)(void* pContextData) = g_0000000141E51BB0->pRelease;
        return pInit(g_0000000141C43D58);
    }
    return &g_0000000141C43D68;
}

// 0x0000000140748070
void sub_0000000140748070(void* pUnused, unsigned char nValue, unsigned long long nPos, unsigned long long nEnd)
{
    (void)pUnused;
    if (nPos < nEnd)
        return;
    char szValue[32];
    sub_00000001401CFEF0(szValue, "%d", nValue);
    if (g_0000000141D3A9F8->bEnabled)
    {
        GetContext_140748070()->pInterface->Set(szValue);
        GetContext_140748070()->pInterface->Commit();
    }
}
