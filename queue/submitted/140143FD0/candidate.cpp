// Iblis-Codex: UNITSND_PlayEventSound (0x004CBDE0, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct Storage_1400781C0
{
    unsigned long long aWords[5];

    Storage_1400781C0(Storage_1400781C0& other);
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

inline Storage_1400781C0::Storage_1400781C0(Storage_1400781C0& other)
{
    aWords[0] = 1;
    sub_00000001400781C0(this, &other);
}
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0

// The handler held in a listener's storage: slot 0 destroys it, slot 1 calls it with the event.
class Handler_1400780C0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};

// A listener: its handler, then a word kept with it.
struct Listener_1400780C0
{
    Storage_1400781C0 tHandler;             // 0x00
    unsigned long long n28;                 // 0x28

    Listener_1400780C0(Listener_1400780C0& other) : tHandler(other.tHandler), n28(other.n28)
    {
    }

    ~Listener_1400780C0()
    {
        Handler_1400780C0* pHandler = (*(const unsigned char*)&tHandler & 1)
            ? (Handler_1400780C0*)(tHandler.aWords[0] & ~1ULL) : (Handler_1400780C0*)&tHandler;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tHandler);
        }
    }

    Handler_1400780C0* Get()
    {
        return (*(const unsigned char*)&tHandler & 1)
            ? (Handler_1400780C0*)(tHandler.aWords[0] & ~1ULL) : (Handler_1400780C0*)&tHandler;
    }

    void operator()(const void* pEvent)
    {
        if (Get())
            Get()->Invoke(pEvent);
    }
};

struct ListenerList_1400780C0
{
    Listener_1400780C0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct D2StatListStrc
{
    char pad00[0x1C];
    int dwFlags;                            // 0x1C
    int dwStateNo;                          // 0x20
    char pad24[0x68 - 0x24];
    D2StatListStrc* pNext;                  // 0x68
    char pad70[0xD0 - 0x70];
    D2StatListStrc* first;                  // 0xD0
    D2StatListStrc* second;                 // 0xD8
};
struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char pad002[0x2C - 2];
    unsigned char nCharClass;               // 0x02C
    char pad02D[0x152 - 0x2D];
    short wStSound;                         // 0x152
    short wStSoundClass;                    // 0x154
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char pad3C[8];
    int nOwnerGUID;                         // 0x44
    char pad48[4];
    int bExcludeFromHighest;                // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x40 - 0x10];
    void* pSequence;                        // 0x040
    char pad048[0x58 - 0x48];
    int n58;                           // 0x058
    char pad05C[0x88 - 0x5C];
    D2StatListStrc* stats;                  // 0x088
    char pad090[0xC8 - 0x90];
    unsigned int nSfxTicks;                 // 0x0C8
    char pad0CC[0x100 - 0xCC];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char nVersion;                 // 0x1BD
};
struct MonSoundsRecord
{
    char pad00[0x74];
    int nTaunt;                             // 0x74
    int nFlee;                              // 0x78
};
struct Settings_077F30
{
    char aPad00[0x14];
    unsigned int nTick;                     // 0x14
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

struct StatRecord;
struct Setting_00000001400A4060;

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern int g_0000000141D6C36C;   // 0x0000000141D6C36C
extern SoundInstance** g_0000000141E122A0;   // 0x0000000141E122A0
// iblis: differs the same object under the type this unit uses
extern unsigned long long g_0000000141E122A8;   // 0x0000000141E122A8
static int g_nTimedHintArgG;   // 0x0000000141ED9F38
static int g_nTimedHintEndTickF;   // 0x0000000141ED9F4C
static int g_bTimedHintActive;   // 0x0000000141ED9F68
static int g_nTimedHintEndTickC;   // 0x0000000141ED9F6C

D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
void* sub_000000014010F530(int nSoundId, void* pUnit, unsigned int nDelay, int nFlags, bool b5);   // 0x000000014010F530
// iblis: differs its result, the new sound's handle, and the delay are used here
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
// iblis: differs the same object, seen through the types this unit names
D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object, seen through the types this unit names
bool sub_0000000140143F40(D2UnitStrc* pUnit);   // 0x0000000140143F40
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140293F90(D2UnitStrc* pUnit, int* pUnitType, int* pClassId, int* pMode);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_0000000140140E60(D2UnitStrc* pUnit);   // 0x0000000140140E60
// iblis: differs the same object, seen through the types this unit names
MonSoundsRecord* sub_0000000140140F20(D2UnitStrc* pUnit);   // 0x0000000140140F20
// iblis: differs the same object, seen through the types this unit names
int sub_00000001400AC8F0(int nSound, int bRoll);   // 0x00000001400AC8F0
int sub_00000001401ABF70(int nMax);   // 0x00000001401ABF70
int sub_00000001401D59C0(D2UnitStrc* pUnit, int nKind);   // 0x00000001401D59C0
Setting_00000001400A4060* sub_00000001400A9920();   // 0x00000001400A9920
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the value its last call leaves is the setting, tested here
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void UNITSND_PlayPlayerSpeech(D2UnitStrc* pUnit, unsigned short nEvent);   // 0x0000000140143630
// iblis: differs the unit and the event number, which the switch above compares as 16 bits

inline int GAME_GetTickCount()
{
    return g_0000000141E11688->nTick;
}
inline void SOUNDINST_SetVolume(void* hSound, int nVolume)
{
    for (SoundInstance** ppSound = g_0000000141E122A0; ppSound != g_0000000141E122A0 + g_0000000141E122A8; ++ppSound)
    {
        if ((*ppSound)->hSound == hSound)
        {
            (*ppSound)->nVolume = nVolume;
            break;
        }
    }
}
inline void UNITSND_WriteSoundTick(D2UnitStrc* pUnit, int nTicks)
{
    D2_ASSERT(pUnit);
    pUnit->nSfxTicks = nTicks;
}
inline int UNITSND_GetUnitSndType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    int nType = pUnit->dwUnitType;
    int nClassId = pUnit->dwClassId;
    int nMode = (unsigned int)nType <= 1 && pUnit->pSequence ? pUnit->n58 : pUnit->mode;
    if (nType == 0)
        sub_0000000140293F90(pUnit, &nType, &nClassId, &nMode);
    return nType;
}
inline int UNITSND_GetTauntSound(D2UnitStrc* pUnit)
{
    MonSoundsRecord* pMonSoundsTxtRecord = sub_0000000140140F20(pUnit);
    if (!pMonSoundsTxtRecord)
        return 0;
    return pMonSoundsTxtRecord->nTaunt;
}
inline void UNITSND_PlayFleeSound(D2UnitStrc* pUnit)
{
    if (sub_0000000140140E60(pUnit) != 1)
        return;
    MonSoundsRecord* pMonSoundsTxtRecord = sub_0000000140140F20(pUnit);
    if (!pMonSoundsTxtRecord)
        return;
    if ((unsigned int)(GAME_GetTickCount() - g_0000000141D6C36C) < 4)
        return;
    const int nDelay = sub_00000001401ABF70(3) + 6;
    sub_000000014010F530(pMonSoundsTxtRecord->nFlee, pUnit, nDelay, 0, false);
    UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
    g_0000000141D6C36C = GAME_GetTickCount();
}
inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pEx = pUnit->stats;
    if (pEx && pEx->dwFlags < 0 && nState)
    {
        for (D2StatListStrc* p = pEx->first; p; p = p->pNext)
        {
            if (p->dwStateNo == nState)
                return p;
        }
        for (D2StatListStrc* p = pEx->second; p; p = p->pNext)
        {
            if (p->dwStateNo == nState)
                return p;
        }
    }
    return nullptr;
}
inline int STATLIST_GetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(pStatList, (nStat << 16) + nLayer, pRecord);
}
inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, const int& nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;

    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}
inline void SOUNDHDR_UpdateTimedHint(int nDelay, int nArg)
{
    if (g_bTimedHintActive)
    {
        if (nArg)
            g_nTimedHintEndTickF = GAME_GetTickCount() + nDelay;
        g_nTimedHintArgG = nArg;
        g_nTimedHintEndTickC = g_nTimedHintEndTickF + 0x32;
    }
}
// 0x1400780C0's body, inlined here.
inline void EVENTS_Notify(char* pTarget, const void* pEvent)
{
    if (!*(const char*)sub_000000014028B4C0())
        return;
    ListenerList_1400780C0* pList = (ListenerList_1400780C0*)pTarget;
    for (Listener_1400780C0* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
    {
        Listener_1400780C0 tListener(*pListener);
        tListener(pEvent);
    }
}

// Plays the sound of an event the server sent for a unit.
// 0x0000000140143FD0
void UNITSND_PlayEventSound(int nUnitId, unsigned char nUnitType, unsigned short nEvent)
{
    D2UnitStrc* pUnit = sub_000000014006DD30(nUnitId, nUnitType);
    if (!pUnit)
        return;

    switch (nEvent)
    {
    case 97:
        sub_000000014010F530(0x111B, pUnit, 0, 0, false);
        return;
    case 10:
    {
        int nSound = sub_00000001400AB7F0("npc_heal");
        if (nSound <= 0)
            nSound = 0xA71;
        void* const hSound = sub_000000014010F530(nSound, pUnit, 0, 0, false);
        if (hSound)
            SOUNDINST_SetVolume(hSound, 0x78);
        return;
    }
    case 100:
        sub_000000014010F530(0x9F9, pUnit, 0, 0, false);
        return;
    case 12:
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 0x44);
        if (!pStatList)
            return;
        const unsigned char nVersion = pUnit->nVersion;
        const int nSkillId = STATLIST_GetStatValue(nVersion, pStatList, 0x15E, 0);
        if (!SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nSkillId))
            return;
        D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(nVersion, nSkillId);
        if (!pSkillsTxtRecord)
            return;
        if (pSkillsTxtRecord->wStSoundClass > 0 && pUnit->dwUnitType == 0 && pUnit->dwClassId == pSkillsTxtRecord->nCharClass)
            sub_000000014010F530(pSkillsTxtRecord->wStSoundClass, pUnit, 0, 0, false);
        else if (pSkillsTxtRecord->wStSound > 0)
            sub_000000014010F530(pSkillsTxtRecord->wStSound, pUnit, 0, 0, false);
        return;
    }
    case 91:
        sub_000000014010F530(sub_0000000140143F40(pUnit) ? 0x1207 : 0x1211, pUnit, 0, 0, false);
        break;
    case 92:
        sub_000000014010F530(sub_0000000140143F40(pUnit) ? 0x1204 : 0x1208, pUnit, 0, 0, false);
        break;
    case 93:
        sub_000000014010F530(sub_0000000140143F40(pUnit) ? 0x1205 : 0x120B, pUnit, 0, 0, false);
        break;
    case 94:
        sub_000000014010F530(sub_0000000140143F40(pUnit) ? 0x1206 : 0x120E, pUnit, 0, 0, false);
        break;
    case 16:
        if (sub_0000000140143F40(pUnit))
            sub_000000014010F530(0x10C2, pUnit, 0, 0, false);
        return;
    case 17:
        if (UNITSND_GetUnitSndType(pUnit) == 1)
        {
            const int nSound = sub_00000001400AC8F0(UNITSND_GetTauntSound(pUnit), 1);
            sub_000000014010F530(nSound, pUnit, 0, 1, false);
        }
        return;
    case 18:
        UNITSND_PlayFleeSound(pUnit);
        return;
    case 19:
    {
        const int nSound = sub_00000001401D59C0(pUnit, 1);
        const bool bMuted = sub_0000000140823E40(sub_00000001400A9920()) == 0;
        D2UnitStrc* const pPlayer = sub_0000000140073B10(g_PlayerIndex);
        sub_000000014010F530(nSound, pPlayer, 0, 1, bMuted);
        return;
    }
    case 13:
        sub_000000014010F530(0xA4A, pUnit, 0, 0, false);
        return;
    case 14:
        sub_000000014010F530(0xA4B, pUnit, 0, 0, false);
        return;
    case 15:
        sub_000000014010F530(0xA19, pUnit, 0, 0, false);
        return;
    case 99:
        SOUNDHDR_UpdateTimedHint(0x19, 1);
        return;
    case 98:
        sub_000000014010F530(8, sub_0000000140073B10(g_PlayerIndex), 0, 0, false);
        return;
    case 101:
    case 102:
    case 103:
    case 104:
        if ((*(char*)&g_0000000141D6826A))
        {
            char* pRegistry = (char*)sub_000000014028B4C0();
            const int nEventId = nEvent;
            EVENTS_Notify(pRegistry + 0x2C8, &nEventId);
        }
        else
        {
            nEvent = 1;
        }
        break;
    default:
        break;
    }

    if (pUnit->dwUnitType == 0)
        UNITSND_PlayPlayerSpeech(pUnit, nEvent);
}
