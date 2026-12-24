// Applies a sound environment's reverb (a SoundEnviron.txt row, or the disable-reverb row when the setting asks for
// it): converts its millibel and time fields and queues the two reverb parts; skips a repeat of the current one.

void* sub_0000000140142530();   // 0x0000000140142530
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the verified body ends in a tail call to the second stage, whose int result is returned; this caller stores it
int sub_000000014009ABC0(const char* szName);   // 0x000000014009ABC0

struct SoundEnvironTxt
{
    char pad00[0x74];
    int nRoom;                              // 0x74
    int nRoomHF;                            // 0x78
    int nRoomLF;                            // 0x7C
    int nDecayTime;                         // 0x80
    int nDecayHFRatio;                      // 0x84
    int nReflections;                       // 0x88
    int nReflectionsDelay;                  // 0x8C
    int nReverb;                            // 0x90
    int nReverbDelay;                       // 0x94
    int nEnvironment;                       // 0x98
    int nEnvironmentSize;                   // 0x9C
    int nEnvironmentDiffusion;              // 0xA0
    int nAirAbsorption;                     // 0xA4
    int nRoomRolloff;                       // 0xA8
    int nFlags;                             // 0xAC
    int nEchoTime;                          // 0xB0
    int nEchoDepth;                         // 0xB4
    int nModulationTime;                    // 0xB8
    char padBC[0xC0 - 0xBC];
};
struct DataTables_14016E790
{
    char pad000[0x538];
    SoundEnvironTxt* pSoundEnvironTxt;      // 0x538
    int nSoundEnvironTxtRecordCount;        // 0x540
};
extern DataTables_14016E790* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141D2591C;   // 0x0000000141D2591C
extern SoundEnvironTxt g_0000000141DEBE90;   // 0x0000000141DEBE90
extern int g_000000014189E354;   // 0x000000014189E354

struct Reverb_14016E790
{
    int nRoom;
    int nRoomHF;
    int nRoomLF;
    float fDecayTime;
    float fDecayHFRatio;
    int nReflections;
    float fReflectionsDelay;
    int nReverb;
    float fReverbDelay;
};
struct Shape_14016E790
{
    int nEnvironment;
    int nEnvironmentSize;
    int nEnvironmentDiffusion;
    float fAirAbsorption;
    float fRoomRolloff;
    int nFlags;
    float fEchoTime;
    int nEchoDepth;
    float fModulationTime;
};

void sub_00000001405E0E30(const Reverb_14016E790* pA, const Shape_14016E790* pB);   // 0x00000001405E0E30
// iblis: differs the two nine-field parts are spelled out here; its own unit keeps them as int arrays

namespace
{
inline SoundEnvironTxt* GetSoundEnvironTxtRecord(int nIndex)
{
    if (g_0000000141D2591C)
        return &g_0000000141DEBE90;
    if (nIndex >= 0 && nIndex < g_0000000141D259F0->nSoundEnvironTxtRecordCount)
        return &g_0000000141D259F0->pSoundEnvironTxt[nIndex];
    return nullptr;
}
}

// 0x000000014016E790
void sub_000000014016E790(int nEnvironment, bool bForce)
{
    if (nEnvironment == g_000000014189E354 && !bForce)
        return;

    SoundEnvironTxt* pRecord;
    if (sub_00000001407B2D20(sub_0000000140142530()))
        pRecord = GetSoundEnvironTxtRecord(sub_000000014009ABC0("ESOUNDENVIRON_DISABLE_REVERB"));
    else
        pRecord = GetSoundEnvironTxtRecord(nEnvironment);

    Reverb_14016E790 tReverb;
    tReverb.nRoom = pRecord->nRoom;
    tReverb.nRoomHF = pRecord->nRoomHF;
    tReverb.nRoomLF = pRecord->nRoomLF;
    tReverb.fDecayTime = pRecord->nDecayTime / 1000.0f;
    tReverb.fDecayHFRatio = pRecord->nDecayHFRatio / 1000.0f;
    tReverb.nReflections = pRecord->nReflections;
    tReverb.fReflectionsDelay = pRecord->nReflectionsDelay / 1000.0f;
    tReverb.nReverb = pRecord->nReverb;
    tReverb.fReverbDelay = pRecord->nReverbDelay / 1000.0f;

    Shape_14016E790 tShape;
    tShape.nEnvironment = pRecord->nEnvironment;
    tShape.nEnvironmentSize = pRecord->nEnvironmentSize;
    tShape.nEnvironmentDiffusion = pRecord->nEnvironmentDiffusion;
    tShape.fAirAbsorption = pRecord->nAirAbsorption / 1000.0f;
    tShape.fRoomRolloff = pRecord->nRoomRolloff / 1000.0f;
    tShape.nFlags = pRecord->nFlags;
    tShape.fEchoTime = pRecord->nEchoTime / 1000.0f;
    tShape.nEchoDepth = pRecord->nEchoDepth;
    tShape.fModulationTime = pRecord->nModulationTime / 1000.0f;

    sub_00000001405E0E30(&tReverb, &tShape);
    g_000000014189E354 = nEnvironment;
}
