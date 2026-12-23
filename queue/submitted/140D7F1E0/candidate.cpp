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
struct System
{
    char unk0x0000[8];
    Link tLink;                             // 0x0008
    char unk0x0018[0x939C];
    float fDistanceFactor;                  // 0x93B4
    float fRolloffScale;                    // 0x93B8
    float fDopplerScale;                    // 0x93BC

    int Set3DSettings(float fDoppler, float fDistance, float fRolloff)
    {
        if (fDoppler < 0.0f)
            return 0x25;
        if (fDistance <= 0.0f)
            return 0x25;
        if (fRolloff < 0.0f)
            return 0x25;
        fDopplerScale = fDoppler;
        fDistanceFactor = fDistance;
        fRolloffScale = fRolloff;
        return 0;
    }
};

// Checks that a system is one of those that exist.
inline int Validate(System* pSystem, System** ppSystem)
{
    if (!pSystem)
        return 0x24;
    SystemList* const pList = static_cast<SystemList*>(g_0000000141998658->pFirst);
    Link* pLink = pList->tHead.pNext;
    do
    {
        if (pLink == &pSystem->tLink)
        {
            *ppSystem = pSystem;
            return 0;
        }
        pLink = pLink->pNext;
    } while (pLink != &pList->tHead);
    return 0x24;
}

// FMOD::System::set3DSettings: the doppler scale, the distance factor and the rolloff scale.
// 0x0000000140D7F1E0
int sub_0000000140D7F1E0(System* pThis, float fDoppler, float fDistance, float fRolloff)
{
    System* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return pSystem->Set3DSettings(fDoppler, fDistance, fRolloff);
}
