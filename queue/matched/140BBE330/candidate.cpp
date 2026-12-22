struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
extern const _GUID g_00000001415E5A38;   // 0x00000001415E5A38

// The interface asked for: QueryInterface, AddRef, Release, and the cookie call at 0x20.
struct Sink_140BBE330
{
    virtual long QueryInterface(const _GUID& riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void Slot3();
    virtual long Remove(unsigned long nCookie);
};

struct Source_140BBE330
{
    virtual long QueryInterface(const _GUID& riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct Helper_140BBE330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned long Release();
    virtual void Slot3();
    virtual void Shutdown();
};

struct Owner_140BBE330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnLost();                  // 0x10
    char unk0x08[0x1C - 0x08];
    unsigned int nCookieC;                  // 0x1C
    unsigned int nCookieA;                  // 0x20
    unsigned int nCookieB;                  // 0x24
    Source_140BBE330* pSource;              // 0x28
    Helper_140BBE330* pHelper;              // 0x30

    void Close();
};

// Takes back the three registrations through the source's interface (a missing registration counts as lost), then
// releases the source and shuts the helper down.
// 0x0000000140BBE330
void Owner_140BBE330::Close()
{
    Sink_140BBE330* pSink = nullptr;
    if (pSource && pSource->QueryInterface(g_00000001415E5A38, reinterpret_cast<void**>(&pSink)) >= 0)
    {
        if (nCookieA != 0xFFFFFFFF && pSink->Remove(nCookieA) == (long)0x80040200)
            OnLost();
        if (nCookieB != 0xFFFFFFFF && pSink->Remove(nCookieB) == (long)0x80040200)
            OnLost();
        pSink->Release();
    }
    nCookieA = 0xFFFFFFFF;
    nCookieB = 0xFFFFFFFF;
    pSink = nullptr;
    if (nCookieC != 0xFFFFFFFF)
    {
        if (pSource && pSource->QueryInterface(g_00000001415E5A38, reinterpret_cast<void**>(&pSink)) >= 0)
        {
            if (pSink->Remove(nCookieC) == (long)0x80040200)
                OnLost();
            pSink->Release();
        }
        nCookieC = 0xFFFFFFFF;
    }
    if (pSource)
    {
        pSource->Release();
        pSource = nullptr;
    }
    if (pHelper)
    {
        pHelper->Shutdown();
        pHelper->Release();
        pHelper = nullptr;
    }
}
