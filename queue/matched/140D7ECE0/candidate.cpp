struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link
{
    Link* pNext;                            // 0x00
    Link* pPrevious;                        // 0x08
    void* pData;                            // 0x10

    // Takes the link out of its list. Not original: it hands back the globals, which makes them be read where the game reads them.
    Holder_0000000140D5E9C0* Remove()
    {
        pPrevious->pNext = pNext;
        pNext->pPrevious = pPrevious;
        Holder_0000000140D5E9C0* const pGlobals = g_0000000141998658;
        pPrevious = this;
        pNext = this;
        pData = nullptr;
        return pGlobals;
    }
};
struct SystemList
{
    void* p00;                              // 0x00
    Link tHead;                             // 0x08
};
struct sub_0000000140DB38F0_Object;
struct RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(RTL_CRITICAL_SECTION* pSection);
void sub_0000000140D81ED0(void* pQueue, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0
int sub_0000000140DAB500(void* pPart);   // 0x0000000140DAB500

// FMOD's own free.
inline void Free(void* pMemory)
{
    sub_0000000140D81ED0(g_0000000141998658->pSettings, static_cast<sub_0000000140DB38F0_Object*>(pMemory));
}
inline int FreeCriticalSection(RTL_CRITICAL_SECTION* pSection)
{
    if (!pSection)
        return 0x25;
    DeleteCriticalSection(pSection);
    Free(pSection);
    return 0;
}
// The thread that streams, with what it shares with the mixer.
struct AsyncThread
{
    char unk0x000[0x158];
    bool bRunning;                          // 0x158
    void* pQueue;                           // 0x160
    char unk0x168[0x18];
    RTL_CRITICAL_SECTION* pQueueSection;    // 0x180

    int Close()
    {
        bRunning = false;
        if (pQueueSection)
        {
            int nResult = sub_0000000140DAB500(this);
            if (nResult != 0)
                return nResult;
            Free(pQueue);
            pQueue = nullptr;
            nResult = FreeCriticalSection(pQueueSection);
            pQueueSection = nullptr;
            if (nResult != 0)
                return nResult;
        }
        return 0;
    }
};
struct Output
{
    virtual int Release();
};
struct System
{
    char unk0x0000[8];
    Link tLink;                             // 0x0008
    char unk0x0020;
    bool bInitialized;                      // 0x0021
    char unk0x0022[0x796];
    Output* pOutput;                        // 0x07B8
    char unk0x07C0[0x9618];
    AsyncThread tAsync;                     // 0x9DD8
    char unk0x9F60[8];
    RTL_CRITICAL_SECTION* pListSection;     // 0x9F68

    int CloseAsync()
    {
        const int nResult = tAsync.Close();
        if (nResult != 0)
            return nResult;
        if (pListSection)
        {
            const int nResult = FreeCriticalSection(pListSection);
            pListSection = nullptr;
            if (nResult != 0)
                return nResult;
        }
        return 0;
    }
};
int sub_0000000140D8CE10(System* pSystem, bool b2);   // 0x0000000140D8CE10
inline bool Contains(Link* pHead, Link* pTarget)
{
    Link* pLink = pHead->pNext;
    do
    {
        if (pLink == pTarget)
            return true;
        pLink = pLink->pNext;
    } while (pLink != pHead);
    return false;
}

// Checks that a system is one of those that exist.
inline int Validate(System* pSystem, System** ppSystem)
{
    if (!pSystem || !Contains(&static_cast<SystemList*>(g_0000000141998658->pFirst)->tHead, &pSystem->tLink))
        return 0x24;
    *ppSystem = pSystem;
    return 0;
}


inline int Release(System* pSystem)
{
    if (pSystem->bInitialized)
    {
        const int nResult = sub_0000000140D8CE10(pSystem, false);
        if (nResult != 0)
            return nResult;
    }
    if (pSystem->pOutput)
    {
        pSystem->pOutput->Release();
        pSystem->pOutput = nullptr;
    }
    pSystem->CloseAsync();
    Holder_0000000140D5E9C0* const pGlobals = pSystem->tLink.Remove();
    sub_0000000140D81ED0(pGlobals->pSettings, reinterpret_cast<sub_0000000140DB38F0_Object*>(pSystem));
    return 0;
}

// FMOD::System::release.
// 0x0000000140D7ECE0
int sub_0000000140D7ECE0(System* pThis)
{
    System* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return Release(pSystem);
}
