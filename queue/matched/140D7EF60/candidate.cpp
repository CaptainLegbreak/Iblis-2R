// iblis: std:c++17
struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link
{
    Link* pNext;                            // 0x00
    Link* pPrevious;                        // 0x08
};
struct SystemList
{
    void* p00;                              // 0x00
    Link tHead;                             // 0x08
};
struct OutputState
{
    void* pPluginData;                      // 0x00
    void* pfnReadFromMixer;                 // 0x08
};
struct Guid;
struct Output
{
    char unk0x000[0x38];
    OutputState tState;                     // 0x038
    char unk0x048[0x48];
    int (*pfnGetNumDrivers)(OutputState* pState, int* pnDrivers);   // 0x090
    int (*pfnGetDriverName)(OutputState* pState, int nDriver, char* szName, int nLength);   // 0x098
    char unk0x0A0[0x78];
    int (*pfnGetDriverInfo)(OutputState* pState, int nDriver, char* szName, int nLength, Guid* pGuid);   // 0x118
};
struct System
{
    char unk0x000[8];
    Link tLink;                             // 0x008
    char unk0x018[9];
    bool bOutputSet;                        // 0x021
    char unk0x022[0x796];
    Output* pOutput;                        // 0x7B8
    int nOutputType;                        // 0x7C0
};
int sub_0000000140D8A9A0(System* pSystem, int nOutputType);   // 0x0000000140D8A9A0
int sub_0000000140D87EF0(System* pSystem, int nFlags);   // 0x0000000140D87EF0
struct D2Interface140DB3F50Strc;
void sub_0000000140DB3F50(D2Interface140DB3F50Strc* p1, void* p2, void* p3);   // 0x0000000140DB3F50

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

inline OutputState* GetState(Output* pOutput)
{
    return pOutput ? &pOutput->tState : nullptr;
}

inline int GetNumDrivers(System* pSystem, int* pnDrivers)
{
    if (!pnDrivers)
        return 0x25;
    if (!pSystem->bOutputSet)
    {
        const int nSet = sub_0000000140D8A9A0(pSystem, pSystem->nOutputType);
        if (nSet != 0)
        {
            *pnDrivers = 0;
            return nSet;
        }
    }
    const int nResult = sub_0000000140D87EF0(pSystem, 0);
    if (nResult != 0)
        return nResult;
    if (pSystem->pOutput->pfnGetNumDrivers)
    {
        pSystem->pOutput->tState.pfnReadFromMixer = reinterpret_cast<void*>(&sub_0000000140DB3F50);
        return pSystem->pOutput->pfnGetNumDrivers(GetState(pSystem->pOutput), pnDrivers);
    }
    *pnDrivers = 0;
    return 0;
}

inline int GetDriverInfo(System* pSystem, int nDriver, char* szName, int nLength, Guid* pGuid)
{
    int nDrivers;
    int nResult = GetNumDrivers(pSystem, &nDrivers);
    if (nResult != 0)
        return nResult;
    if (nDriver < 0 || nDriver >= nDrivers)
        return 0x25;
    if (!pSystem->bOutputSet)
    {
        nResult = sub_0000000140D8A9A0(pSystem, pSystem->nOutputType);
        if (nResult != 0)
            return nResult;
    }
    if (pSystem->pOutput->pfnGetDriverInfo)
    {
        pSystem->pOutput->tState.pfnReadFromMixer = reinterpret_cast<void*>(&sub_0000000140DB3F50);
        return pSystem->pOutput->pfnGetDriverInfo(GetState(pSystem->pOutput), nDriver, szName, nLength, pGuid);
    }
    if (pSystem->pOutput->pfnGetDriverName)
    {
        pSystem->pOutput->tState.pfnReadFromMixer = reinterpret_cast<void*>(&sub_0000000140DB3F50);
        return pSystem->pOutput->pfnGetDriverName(GetState(pSystem->pOutput), nDriver, szName, nLength);
    }
    return 0;
}

// FMOD::System::getDriverInfo.
// 0x0000000140D7EF60
int sub_0000000140D7EF60(System* pThis, int nDriver, char* szName, int nLength, Guid* pGuid)
{
    System* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return GetDriverInfo(pSystem, nDriver, szName, nLength, pGuid);
}
