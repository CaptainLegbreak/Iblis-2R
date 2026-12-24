// Stores the two volumes in the settings, applies them to the main voice and then to every active voice in the
// system's list; returns the first error, or 0 (also when the object is still loading).
struct Settings_140D61E60
{
    char aUnk000[0x194];
    float fMaster;                          // 0x194
    char aUnk198[0xBC];
    float fFirst;                           // 0x254
    float fSecond;                          // 0x258
};
struct Voice_140D61E60
{
    char aUnk000[0x8];
    struct Link_140D61E60* pLinkNext;       // 0x008 (list link at +8)
    char aUnk010[0x230];
    int nState;                             // 0x240
};
struct Link_140D61E60
{
    Link_140D61E60* pPrev;
    Link_140D61E60* pNext;
};
inline Voice_140D61E60* FromLink_140D61E60(Link_140D61E60* pLink)
{
    return pLink ? reinterpret_cast<Voice_140D61E60*>(reinterpret_cast<char*>(pLink) - 8) : nullptr;
}
struct System_140D61E60
{
    char aUnk0000[0xA228];
    Link_140D61E60 tVoices;                 // 0xA228
};
struct Mixer_140D61E60
{
    char aUnk00[0x10];
    System_140D61E60* pSystem;              // 0x10
    int nLoading;                           // 0x18
    char aUnk1C[0xC];
    Settings_140D61E60* pSettings;          // 0x28
};
int sub_0000000140D616E0(Mixer_140D61E60* pThis, float fMaster);   // 0x0000000140D616E0
int sub_0000000140D61A60(Mixer_140D61E60* pThis, Voice_140D61E60* pVoice, float fMaster);   // 0x0000000140D61A60
// 0x0000000140D61E60
int sub_0000000140D61E60(Mixer_140D61E60* pThis, float fFirst, float fSecond)
{
    if (pThis->nLoading > 0)
        return 0;
    pThis->pSettings->fSecond = fSecond;
    pThis->pSettings->fFirst = fFirst;
    int nResult = sub_0000000140D616E0(pThis, pThis->pSettings->fMaster);
    if (nResult)
        return nResult;
    for (Voice_140D61E60* pVoice = FromLink_140D61E60(pThis->pSystem->tVoices.pNext);
         pVoice != reinterpret_cast<Voice_140D61E60*>(&pThis->pSystem->tVoices);
         pVoice = FromLink_140D61E60(reinterpret_cast<Link_140D61E60*>(pVoice->pLinkNext)))
    {
        if (pVoice->nState == 1)
        {
            nResult = sub_0000000140D61A60(pThis, pVoice, pThis->pSettings->fMaster);
            if (nResult)
                return nResult;
        }
    }
    return 0;
}
