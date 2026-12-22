struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link_140D5AD50 { Link_140D5AD50* pNext; Link_140D5AD50* pPrev; };
struct Registry_140D5AD50 { void* pUnk00; Link_140D5AD50 tHead; };

// The FMOD system: its 3D settings are kept beside it.
struct Entry_140D5AD50
{
    void* pUnk00;
    Link_140D5AD50 tLink;                   // 0x08
    char aUnk18[0x93B4 - 0x18];
    float fDistanceFactor;                  // 0x93B4
    float fRolloffScale;                    // 0x93B8
    float fDopplerScale;                    // 0x93BC
};

struct Source_140D5AD50
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual bool IsReady();
    char aUnk08[0x10];
    Entry_140D5AD50* pEntry;                // 0x18
};

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
int sub_0000000140D7F1E0(Entry_140D5AD50* pSystem, float fDopplerScale, float fDistanceFactor, float fRolloffScale);   // 0x0000000140D7F1E0

// Sets the 3D rolloff scale, keeping the doppler scale and the distance factor (twin of 0x140D5AC80).
// 0x0000000140D5AD50
bool sub_0000000140D5AD50(Source_140D5AD50* pSource, float fRolloffScale)
{
    const char* szError;
    if (!pSource->IsReady())
    {
        szError = "FMOD is not initialized, read SoundEngine.h for how to setup the engine";
    }
    else
    {
        Entry_140D5AD50* pEntry = pSource->pEntry;
        if (pEntry)
        {
            Registry_140D5AD50* pRegistry = (Registry_140D5AD50*)g_0000000141998658->pFirst;
            Link_140D5AD50* pLink = pRegistry->tHead.pNext;
            do
            {
                if (pLink == &pEntry->tLink)
                {
                    if (sub_0000000140D7F1E0(pEntry, pEntry->fDopplerScale, pEntry->fDistanceFactor, fRolloffScale) == 0)
                        return true;
                    break;
                }
                pLink = pLink->pNext;
            } while (pLink != &pRegistry->tHead);
        }
        szError = "Failed to get global 3D audio factors, number of game units per not set";
    }
    sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", szError);
    return false;
}
