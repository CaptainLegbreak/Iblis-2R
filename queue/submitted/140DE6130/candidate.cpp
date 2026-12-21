// Stores the two volumes in the settings, applies them to the main voice and then to every active voice in the
// system's list; returns the first error, or 0 (also when the object is still loading).
struct Settings_140DE6130
{
    char aUnk000[0x194];
    float fMaster;                          // 0x194
    char aUnk198[0xBC];
    float fFirst;                           // 0x254
    float fSecond;                          // 0x258
};
struct Voice_140DE6130
{
    char aUnk000[0x8];
    struct Link_140DE6130* pLinkNext;       // 0x008 (list link at +8)
    char aUnk010[0x230];
    int nState;                             // 0x240
};
struct Link_140DE6130
{
    Link_140DE6130* pPrev;
    Link_140DE6130* pNext;
};
inline Voice_140DE6130* FromLink_140DE6130(Link_140DE6130* pLink)
{
    return pLink ? reinterpret_cast<Voice_140DE6130*>(reinterpret_cast<char*>(pLink) - 8) : nullptr;
}
struct System_140DE6130
{
    char aUnk0000[0xA228];
    Link_140DE6130 tVoices;                 // 0xA228
};
struct Mixer_140DE6130
{
    char aUnk00[0x10];
    System_140DE6130* pSystem;              // 0x10
    int nLoading;                           // 0x18
    char aUnk1C[0xC];
    Settings_140DE6130* pSettings;          // 0x28
};
int sub_0000000140DE59B0(Mixer_140DE6130* pThis, float fMaster);   // 0x0000000140DE59B0
int sub_0000000140DE5D30(Mixer_140DE6130* pThis, Voice_140DE6130* pVoice, float fMaster);   // 0x0000000140DE5D30
// 0x0000000140DE6130
int sub_0000000140DE6130(Mixer_140DE6130* pThis, float fFirst, float fSecond)
{
    if (pThis->nLoading > 0)
        return 0;
    pThis->pSettings->fSecond = fSecond;
    pThis->pSettings->fFirst = fFirst;
    int nResult = sub_0000000140DE59B0(pThis, pThis->pSettings->fMaster);
    if (nResult)
        return nResult;
    for (Voice_140DE6130* pVoice = FromLink_140DE6130(pThis->pSystem->tVoices.pNext);
         pVoice != reinterpret_cast<Voice_140DE6130*>(&pThis->pSystem->tVoices);
         pVoice = FromLink_140DE6130(reinterpret_cast<Link_140DE6130*>(pVoice->pLinkNext)))
    {
        if (pVoice->nState == 1)
        {
            nResult = sub_0000000140DE5D30(pThis, pVoice, pThis->pSettings->fMaster);
            if (nResult)
                return nResult;
        }
    }
    return 0;
}
