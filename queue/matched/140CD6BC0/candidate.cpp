typedef int FMOD_RESULT;
struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
struct Link_140CD6BC0 { Link_140CD6BC0* pNext; Link_140CD6BC0* pPrev; };
struct Registry_140CD6BC0 { void* pUnk00; Link_140CD6BC0 tHead; };
struct Entry_140CD6BC0 { void* pUnk00; Link_140CD6BC0 tLink; };

struct Source_140CD6BC0
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual bool IsReady();
    char aUnk08[0x10];
    Entry_140CD6BC0* pEntry;                // 0x18
};

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
const char* FMOD_ErrorString(FMOD_RESULT errcode);   // 0x0000000140CD3AF0
int sub_0000000140CFA920(Entry_140CD6BC0* pSystem, int* pSampleRate, int* pFormat, int* pNumOutputChannels, int* pMaxInputChannels, int* pResampleMethod, int* pBits);   // 0x0000000140CFA920
// iblis: differs FMOD Ex System::getSoftwareFormat on the sound system; another unit reads the same six out-parameters as image fields

// Reads the output sample rate of the FMOD system.
// 0x0000000140CD6BC0
bool sub_0000000140CD6BC0(Source_140CD6BC0* pSource, int* pSampleRate)
{
    if (!pSource->IsReady())
    {
        sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "FMOD is not initialized, read SoundEngine.h for how to setup the engine");
        return false;
    }
    FMOD_RESULT nResult;
    Entry_140CD6BC0* pEntry = pSource->pEntry;
    if (pEntry)
    {
        Registry_140CD6BC0* pRegistry = (Registry_140CD6BC0*)g_00000001418A95B8->pFirst;
        Link_140CD6BC0* pLink = pRegistry->tHead.pNext;
        do
        {
            if (pLink == &pEntry->tLink)
            {
                nResult = sub_0000000140CFA920(pEntry, pSampleRate, nullptr, nullptr, nullptr, nullptr, nullptr);
                if (nResult == 0)
                    return true;
                goto Failed;
            }
            pLink = pLink->pNext;
        } while (pLink != &pRegistry->tHead);
    }
    nResult = 0x24;
Failed:
    sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "Failed to GetGlobalOutputSampleRate: ", FMOD_ErrorString(nResult));
    return false;
}
