#include "D2Assert.h"

struct Environment_140252040
{
    int nStep;                              // 0x00
    int n04;                              // 0x04
    float fTime;                            // 0x08
    char pC[0x10];                          // 0x0C
    unsigned char aColour[3];               // 0x1C
    char p1F[0x0D];                         // 0x1F
    int nUnitsPerDegree;                               // 0x2C
    int nAngle;                              // 0x30
    int bEclipse;                             // 0x34
};
struct Holder_1401F80B0
{
    void* p00;                              // 0x00
    Environment_140252040* pEnvironment;    // 0x08
    char p10[0x10];                         // 0x10
    unsigned char nAct;                     // 0x20
};
struct CycleStep_140252040
{
    int nAngle;                              // 0x00
    int n04;                              // 0x04
    int unused;                             // 0x08
};
extern CycleStep_140252040 g_00000001418FFA60[];   // 0x00000001418FFA60
extern int g_00000001418FFAA0;   // 0x00000001418FFAA0
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
struct Object_140A0AB70;
void ENVIRONMENT_UpdateLightIntensity(Object_140A0AB70*, int, int);   // 0x0000000140251E90
void sub_0000000140252040(Environment_140252040*, int, int);   // 0x0000000140252040

struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct D2UnitStrc
{
    char unk0x000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
struct Level_1400ED910
{
    char unk0x000[0x1F8];
    int nId;                                // 0x1F8
};
struct RoomEx_1400ED910
{
    char unk0x00[0x90];
    Level_1400ED910* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomEx_1400ED910* data;              // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400988D0();   // 0x00000001400988D0
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs its callers test the result it leaves in eax
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
struct Clock_1400ED910
{
    char a[8];
    unsigned int nTick;                     // 0x08
};
extern int g_0000000141DEB1AC;   // 0x0000000141DEB1AC
extern int g_0000000141DEAD84;   // 0x0000000141DEAD84
extern int g_0000000141DEAD80;   // 0x0000000141DEAD80
extern unsigned int g_0000000141DEAD8C;   // 0x0000000141DEAD8C
extern int g_0000000141DEAD54;   // 0x0000000141DEAD54
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

inline D2UnitStrc* GetPlayer() { return reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex)); }
inline unsigned char GetVersion(const D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
inline unsigned char GetGameVersion() { return GetPlayer() ? GetVersion(GetPlayer()) : g_0000000141C78ABF; }
inline D2ActiveRoomStrc* GetPlayerRoom()
{
    D2UnitStrc* const pPlayer = GetPlayer();
    return pPlayer ? UNITS_GetRoom(pPlayer) : nullptr;
}
// Sets the light of the day to a step of its cycle.
inline void ENVIRONMENT_SetCycle(unsigned char nVersion, Holder_1401F80B0* pAct, D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pAct);
    Environment_140252040* const pEnvironment = pAct->pEnvironment;
    D2_ASSERT(pEnvironment);
    pEnvironment->nStep = 5;
    pEnvironment->fTime = 0;
    pEnvironment->n04 = g_00000001418FFA60[5].n04;
    int nLevel = 0;
    if (pRoom)
        nLevel = pRoom->data->pLevel->nId;
    const int nAct = DATATBLS_GetActFromLevel(nVersion, nLevel);
    ENVIRONMENT_UpdateLightIntensity(reinterpret_cast<Object_140A0AB70*>(pEnvironment), nLevel, nAct);
    pEnvironment->bEclipse = 1;
    const CycleStep_140252040& t = g_00000001418FFA60[pEnvironment->nStep];
    pEnvironment->n04 = t.n04;
    pEnvironment->fTime = static_cast<float>(t.nAngle * pEnvironment->nUnitsPerDegree);
    ENVIRONMENT_UpdateLightIntensity(reinterpret_cast<Object_140A0AB70*>(pEnvironment), nLevel, nAct);
    sub_0000000140252040(pEnvironment, nLevel, pAct->nAct);
    if (nLevel == 120 || nLevel == 137)
    {
        pEnvironment->aColour[0] = 0xF5;
        pEnvironment->aColour[1] = 0xF0;
        pEnvironment->aColour[2] = 0xFF;
    }
}
inline void ShakeCamera(int nKind, int nIn, int nLength, int nOut)
{
    if (!sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_00000001400988D0())))
        return;
    if (nLength)
    {
        g_0000000141DEB1AC = nIn;
        g_0000000141DEAD84 = nLength;
        g_0000000141DEAD80 = nOut;
        g_0000000141DEAD8C = reinterpret_cast<Clock_1400ED910*>(g_0000000141D22448)->nTick;
        g_0000000141DEAD54 = nKind;
    }
}

// The eclipse: turns the light dark, shakes the camera and plays its sound.
// 0x00000001400ED910
void sub_00000001400ED910()
{
    if (g_0000000141C790A8)
    {
        const unsigned char nVersion = GetGameVersion();
        D2ActiveRoomStrc* const pRoom = GetPlayerRoom();
        ENVIRONMENT_SetCycle(nVersion, g_0000000141C790A8, pRoom);
    }
    ShakeCamera(6, 4000, 10000, 4000);
    SOUNDINST_PlaySound(0x1220, nullptr, nullptr, nullptr, false);
}
