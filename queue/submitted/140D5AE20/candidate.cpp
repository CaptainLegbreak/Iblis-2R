typedef int FMOD_RESULT;
struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link_140D5AE20 { Link_140D5AE20* pNext; Link_140D5AE20* pPrev; };
struct Registry_140D5AE20 { void* pUnk00; Link_140D5AE20 tHead; };
struct Entry_140D5AE20 { void* pUnk00; Link_140D5AE20 tLink; };

struct Source_140D5AE20
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual bool IsReady();
    char aUnk08[0x10];
    Entry_140D5AE20* pEntry;                // 0x18
};

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
const char* FMOD_ErrorString(FMOD_RESULT errcode);   // 0x0000000140D57D50
int sub_0000000140D7EBF0(Entry_140D5AE20* pSystem, int* pSampleRate, int* pFormat, int* pNumOutputChannels, int* pMaxInputChannels, int* pResampleMethod, int* pBits);   // 0x0000000140D7EBF0
// iblis: differs FMOD Ex System::getSoftwareFormat on the sound system; another unit reads the same six out-parameters as image fields

// Reads the output sample rate of the FMOD system.
// 0x0000000140D5AE20
bool sub_0000000140D5AE20(Source_140D5AE20* pSource, int* pSampleRate)
{
    if (!pSource->IsReady())
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "FMOD is not initialized, read SoundEngine.h for how to setup the engine");
        return false;
    }
    FMOD_RESULT nResult;
    Entry_140D5AE20* pEntry = pSource->pEntry;
    if (pEntry)
    {
        Registry_140D5AE20* pRegistry = (Registry_140D5AE20*)g_0000000141998658->pFirst;
        Link_140D5AE20* pLink = pRegistry->tHead.pNext;
        do
        {
            if (pLink == &pEntry->tLink)
            {
                nResult = sub_0000000140D7EBF0(pEntry, pSampleRate, nullptr, nullptr, nullptr, nullptr, nullptr);
                if (nResult == 0)
                    return true;
                goto Failed;
            }
            pLink = pLink->pNext;
        } while (pLink != &pRegistry->tHead);
    }
    nResult = 0x24;
Failed:
    sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "Failed to GetGlobalOutputSampleRate: ", FMOD_ErrorString(nResult));
    return false;
}
