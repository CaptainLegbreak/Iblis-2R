// Creates the text services thread manager, turns it on in UI-less mode and registers this object's two sinks with it.
struct _GUID { unsigned long Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
struct IUnknown
{
    virtual long QueryInterface(const _GUID& tId, void** ppOut);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ThreadManager_140BBE1A0 : IUnknown
{
    virtual long Slot3(); virtual long Slot4(); virtual long Slot5(); virtual long Slot6(); virtual long Slot7();
    virtual long Slot8(); virtual long Slot9(); virtual long Slot10(); virtual long Slot11(); virtual long Slot12(); virtual long Slot13();
    virtual long ActivateEx(unsigned long* pClient, unsigned long nFlags);   // slot 14
};
struct Source_140BBE1A0 : IUnknown
{
    virtual long AdviseSink(const _GUID& tId, void* pSink, unsigned long* pCookie);
};
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const _GUID& tClass, IUnknown* pOuter, unsigned long nContext, const _GUID& tId, void** ppOut);

extern const _GUID g_00000001415E59D8;   // 0x00000001415E59D8
extern const _GUID g_00000001415E59E8;   // 0x00000001415E59E8
extern const _GUID g_00000001415E5A08;   // 0x00000001415E5A08
extern const _GUID g_00000001415E5A28;   // 0x00000001415E5A28
extern const _GUID g_00000001415E5A38;   // 0x00000001415E5A38
extern const _GUID g_00000001415E5A48;   // 0x00000001415E5A48
extern const _GUID g_00000001415E5A58;   // 0x00000001415E5A58

struct TextServices_140BBE1A0
{
    void* pSinkA;                           // 0x00
    void* pSinkB;                           // 0x08
    void* pSinkC;                           // 0x10
    int nRefs;                              // 0x18
    unsigned long nCookieA;                 // 0x1C
    unsigned long nCookieB;                 // 0x20
    unsigned long nCookieC;                 // 0x24
    IUnknown* pManager;                     // 0x28
    ThreadManager_140BBE1A0* pManagerEx;    // 0x30
    unsigned long nClient;                  // 0x38

    bool Start(int nA);
    __forceinline bool First()
    {
        Source_140BBE1A0* pSource = nullptr;
        if (pManager->QueryInterface(g_00000001415E5A38, (void**)&pSource) < 0)
        {
            if (pSource)
                pSource->Release();
            return false;
        }
        if (pSource->AdviseSink(g_00000001415E5A48, this, &nCookieA) < 0)
        {
            nCookieA = (unsigned long)-1;
            pSource->Release();
            return false;
        }
        pSource->Release();
            return true;
    }
    __forceinline bool Second()
    {
        Source_140BBE1A0* pSource = nullptr;
        if (pManager->QueryInterface(g_00000001415E5A38, (void**)&pSource) < 0)
        {
            if (pSource)
                pSource->Release();
            return false;
        }
        if (pSource->AdviseSink(g_00000001415E59E8, &pSinkB, &nCookieB) < 0)
        {
            nCookieB = (unsigned long)-1;
            pSource->Release();
            return false;
        }
        if (pSource->AdviseSink(g_00000001415E5A08, &pSinkC, &nCookieC) < 0)
        {
            nCookieC = (unsigned long)-1;
            pSource->Release();
            return true;
        }
        pSource->Release();
        return true;
    }


};

// 0x0000000140BBE1A0
bool TextServices_140BBE1A0::Start(int nA)
{
    IUnknown* pNew = nullptr;
    long nResult = CoCreateInstance(g_00000001415E5A58, nullptr, 1, g_00000001415E59D8, (void**)&pNew);
    if (!pNew)
        return false;
    if (nResult < 0)
    {
        pNew->Release();
        return false;
    }
    pManager = pNew;
    pNew->QueryInterface(g_00000001415E5A28, (void**)&pManagerEx);
    if (pManagerEx)
        pManagerEx->ActivateEx(&nClient, 4);

    if (!First())
        return false;
    if (!Second())
        return false;
    return true;
}
