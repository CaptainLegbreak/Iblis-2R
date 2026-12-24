// Iblis-Codex: UNITSND_UpdateFootsteps (0x004CAF60, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

#define MINIMUM(a, b) ((a) < (b) ? (a) : (b))

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x40 - 0x10];
    void* pSequence;                        // 0x040
    char pad048[0x58 - 0x48];
    int nSeqMode;                           // 0x058
    int nSeqCurrentFramePrecise;            // 0x05C
    int nPrevFramePrecise;                  // 0x060
    unsigned int dwFrameCountPrecise;       // 0x064
    short wAnimSpeed;                       // 0x068
    char pad06A[0xD0 - 0x6A];
    unsigned int nSfxStepTicks;             // 0x0D0
    char pad0D4[0x1BD - 0xD4];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1400670E0
{
    char pad00[0x32];
    short nBaseId;                          // 0x32
};
struct D2DataTablesStrc
{
    char pad0000[0xF98];
    int nMonStatsTxtRecordCount;            // 0x0F98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct MonSoundsRecord
{
    char pad00[0x58];
    unsigned int nFootstepLayer;            // 0x58
    unsigned int nFsCnt;                    // 0x5C
    unsigned int nFsOff;                    // 0x60
    unsigned int nFsPrb;                    // 0x64
};
struct Settings_077F30
{
    char aPad00[0x14];
    unsigned int nTick;                     // 0x14
    float fRate;                            // 0x18
};
#pragma pack(push, 4)
struct SoundInstance
{
    char aPad00[0xC];
    void* hSound;                           // 0x0C
    char aPad14[0x10];
    int nVolume;                            // 0x24
};
#pragma pack(pop)

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern SoundInstance** g_0000000141D23060;   // 0x0000000141D23060
// iblis: differs the same object under the type this unit uses
extern unsigned long long g_0000000141D23068;   // 0x0000000141D23068
int sub_000000014011BA40(D2UnitStrc* pUnit);   // 0x000000014011BA40
// iblis: differs the same object, seen through the types this unit names
int sub_000000014011BAA0(D2UnitStrc* pUnit);   // 0x000000014011BAA0
MonSoundsRecord* sub_000000014011BB00(D2UnitStrc* pUnit);   // 0x000000014011BB00
// iblis: differs the same object, seen through the types this unit names
void sub_000000014024CFD0(D2UnitStrc* pUnit, int* pUnitType, int* pClassId, int* pMode);   // 0x000000014024CFD0
// iblis: differs this unit's own view of the types; same registers and sizes
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
bool sub_0000000140171A60(D2UnitStrc* pUnit);   // 0x0000000140171A60
int UNITSND_GetFootstepSound(D2UnitStrc* pUnit, int bLayer);   // 0x000000014011C480
void* sub_00000001400F0180(int nSoundId, void* pUnit, unsigned int nDelay, void* p4, bool b5);   // 0x00000001400F0180
// iblis: differs its result, the new sound's handle, and the delay are used here
int sub_000000014016E620(int nMax);   // 0x000000014016E620
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline void SOUNDINST_SetVolume(void* hSound, int nVolume)
{
    for (SoundInstance** ppSound = g_0000000141D23060; ppSound != g_0000000141D23060 + g_0000000141D23068; ++ppSound)
    {
        if ((*ppSound)->hSound == hSound)
        {
            (*ppSound)->nVolume = nVolume;
            break;
        }
    }
}
__forceinline int UNITSND_GetMonsterBaseId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    int nType = pUnit->dwUnitType;
    int nClassId = pUnit->dwClassId;
    int nMode = (unsigned int)nType <= 1 && pUnit->pSequence ? pUnit->nSeqMode : pUnit->mode;
    int nBaseId;
    if (nType == 0)
    {
        sub_000000014024CFD0(pUnit, &nType, &nClassId, &nMode);
        nBaseId = nClassId;
    }
    else
    {
        nBaseId = nClassId;
        if (nType == 1)
        {
            Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, nClassId);
            if (pRecord)
                nBaseId = pRecord->nBaseId;
        }
    }
    return nBaseId;
}
__forceinline int UNITSND_IsMonsterWalkMode(D2UnitStrc* pUnit, int nMode, unsigned char nVersion)
{
    const int nBaseId = UNITSND_GetMonsterBaseId(pUnit);
    const short nClass = nBaseId >= 0 && nBaseId < DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount ? nBaseId : -1;

    int bWalk = 0;
    if (nMode == 2 || nMode == 0xF)
        bWalk = 1;

    if (nClass == 0xF && nMode == 1)
        bWalk = 1;
    else if (nClass == 0x6E)
        bWalk = nMode == 8;

    return bWalk;
}
inline int Absolute(int nValue)
{
    return nValue < 0 ? -nValue : nValue;
}
__forceinline int SKILLDESC_GetCyclicDistance(int nFrame, int nOffset, int nStepLength)
{
    int nFrameMod;
    int nOffsetMod;
    if (!(nStepLength & (nStepLength - 1)))
    {
        nFrameMod = nFrame & (nStepLength - 1);
        nOffsetMod = nOffset & (nStepLength - 1);
    }
    else
    {
        nFrameMod = nFrame % nStepLength;
        nOffsetMod = nOffset % nStepLength;
    }
    const int nDirect = Absolute(nOffsetMod - nFrameMod);
    const int nForward = Absolute(nOffsetMod - nFrameMod - nStepLength);
    const int nBackward = Absolute(nFrameMod - nOffsetMod - nStepLength);
    return MINIMUM(MINIMUM(nDirect, nForward), nBackward);
}

// Plays a unit's footstep when its animation reaches one, and now and then the layered sound a monster adds to it.
// 0x000000014011C980
void UNITSND_UpdateFootsteps(D2UnitStrc* pUnit)
{
    const int nType = sub_000000014011BA40(pUnit);
    const int nMode = sub_000000014011BAA0(pUnit);
    const unsigned char nVersion = !pUnit ? 0 : pUnit->nVersion;
    if (nType == 1 && !UNITSND_IsMonsterWalkMode(pUnit, nMode, nVersion))
        return;

    const unsigned int nFrameCount = pUnit->dwFrameCountPrecise;
    const int nSpeed = pUnit->wAnimSpeed;
    const int nFrame = pUnit->nSeqCurrentFramePrecise;
    if (!nSpeed)
        return;
    if ((*(char*)&g_0000000141C79046) && sub_0000000140171A60(pUnit))
        return;

    unsigned int nSteps = 2;
    unsigned int nOffset = 0;
    unsigned int nLayerSound = 0;
    unsigned int nChance = 100;
    if (nType == 1)
    {
        MonSoundsRecord* pMonSoundsTxtRecord = sub_000000014011BB00(pUnit);
        if (pMonSoundsTxtRecord)
        {
            nOffset = pMonSoundsTxtRecord->nFsOff << 8;
            nSteps = pMonSoundsTxtRecord->nFsCnt;
            nLayerSound = pMonSoundsTxtRecord->nFootstepLayer;
            nChance = pMonSoundsTxtRecord->nFsPrb;
            if (!nSteps)
                return;
        }
    }

    const unsigned int nPeriod = nFrameCount / (nSteps * nSpeed);
    const unsigned int nTick = g_0000000141D22448->nTick;
    const unsigned int nElapsed = g_0000000141D22448->nTick - pUnit->nSfxStepTicks;
    if (nSteps > 1 && nElapsed < nPeriod * 2 / 3)
        return;

    const unsigned int nStepLength = nFrameCount / nSteps;
    const int nNextFrame = nFrame + (int)((float)nSpeed * g_0000000141D22448->fRate);
    const int nDist = SKILLDESC_GetCyclicDistance(nFrame, nOffset, nStepLength);
    const int nDistNext = SKILLDESC_GetCyclicDistance(nNextFrame, nOffset, nStepLength);
    const int nDistPrev = SKILLDESC_GetCyclicDistance(pUnit->nPrevFramePrecise, nOffset, nStepLength);
    if (nDist >= nDistNext || nDist >= nDistPrev)
        return;

    int bRun = 0;
    if (nType == 0)
    {
        if (nMode == 3)
            bRun = 1;
    }
    else if (nType == 1)
    {
        if (nMode == 0xF)
            bRun = 1;
    }

    void* const hSound = sub_00000001400F0180(UNITSND_GetFootstepSound(pUnit, bRun), pUnit, 0, nullptr, false);
    if (hSound)
    {
        int nVolume = 0xFF;
        if (pUnit != sub_000000014006B290(g_PlayerIndex))
            nVolume = 0xC8;
        if (nElapsed > nPeriod * 3 / 2)
            nVolume = nVolume * 160 / 255;
        SOUNDINST_SetVolume(hSound, nVolume);
    }

    if (nLayerSound && (unsigned int)sub_000000014016E620(100) < nChance)
        sub_00000001400F0180(nLayerSound, pUnit, 0, nullptr, false);

    pUnit->nSfxStepTicks = nTick;
}
