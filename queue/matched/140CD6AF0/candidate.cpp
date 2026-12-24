struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
struct Link_140CD6AF0 { Link_140CD6AF0* pNext; Link_140CD6AF0* pPrev; };
struct Registry_140CD6AF0 { void* pUnk00; Link_140CD6AF0 tHead; };

// The FMOD system: its 3D settings are kept beside it.
struct Entry_140CD6A20
{
    void* pUnk00;
    Link_140CD6AF0 tLink;                   // 0x08
    char aUnk18[0x93B4 - 0x18];
    float fDistanceFactor;                  // 0x93B4
    float fRolloffScale;                    // 0x93B8
    float fDopplerScale;                    // 0x93BC
};

struct Source_140CD6AF0
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual bool IsReady();
    char aUnk08[0x10];
    Entry_140CD6A20* pEntry;                // 0x18
};

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
int sub_0000000140CFAF10(Entry_140CD6A20* pSystem, float fDopplerScale, float fDistanceFactor, float fRolloffScale);   // 0x0000000140CFAF10

// Sets the 3D rolloff scale, keeping the doppler scale and the distance factor (twin of 0x140CD6A20).
// 0x0000000140CD6AF0
bool sub_0000000140CD6AF0(Source_140CD6AF0* pSource, float fRolloffScale)
{
    const char* szError;
    if (!pSource->IsReady())
    {
        szError = "FMOD is not initialized, read SoundEngine.h for how to setup the engine";
    }
    else
    {
        Entry_140CD6A20* pEntry = pSource->pEntry;
        if (pEntry)
        {
            Registry_140CD6AF0* pRegistry = (Registry_140CD6AF0*)g_00000001418A95B8->pFirst;
            Link_140CD6AF0* pLink = pRegistry->tHead.pNext;
            do
            {
                if (pLink == &pEntry->tLink)
                {
                    if (sub_0000000140CFAF10(pEntry, pEntry->fDopplerScale, pEntry->fDistanceFactor, fRolloffScale) == 0)
                        return true;
                    break;
                }
                pLink = pLink->pNext;
            } while (pLink != &pRegistry->tHead);
        }
        szError = "Failed to get global 3D audio factors, number of game units per not set";
    }
    sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", szError);
    return false;
}
