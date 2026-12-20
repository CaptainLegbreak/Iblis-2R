// When the range is not empty and the feature is on, formats the value as a decimal string and passes it to a Steam
// interface (slot 7), then commits (slot 10); the interface comes from the Steam module context, or the static one
// when Steam is not loaded.
struct ISteam_1407B7D20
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

struct Context_1407B7D20
{
    ISteam_1407B7D20* pInterface;
};

struct sub_00000001407B6C00_Client
{
    char unk0x00[0x80];
    Context_1407B7D20* (*pRelease)(void* pContextData);              // +0x80
};
// iblis: differs the +0x80 entry returns the initialised context here
typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20

extern char g_0000000141D32F78[];   // 0x0000000141D32F78
extern Context_1407B7D20 g_0000000141D32F88;   // 0x0000000141D32F88

struct Settings_1407B7D20
{
    char unk0x00[8];
    bool bEnabled;                          // 0x08
};
extern Settings_1407B7D20* g_0000000141E29C78;   // 0x0000000141E29C78

int sub_0000000140212F60(char* pBuffer, const char* pFormat, ...);   // 0x0000000140212F60

inline Context_1407B7D20* GetContext_1407B7D20()
{
    if (g_0000000141F40E20)
    {
        Context_1407B7D20* (*pInit)(void* pContextData) = g_0000000141F40E20->pRelease;
        return pInit(g_0000000141D32F78);
    }
    return &g_0000000141D32F88;
}

// 0x00000001407B7D20
void sub_00000001407B7D20(void* pUnused, unsigned char nValue, unsigned long long nPos, unsigned long long nEnd)
{
    (void)pUnused;
    if (nPos < nEnd)
        return;
    char szValue[32];
    sub_0000000140212F60(szValue, "%d", nValue);
    if (g_0000000141E29C78->bEnabled)
    {
        GetContext_1407B7D20()->pInterface->Set(szValue);
        GetContext_1407B7D20()->pInterface->Commit();
    }
}
