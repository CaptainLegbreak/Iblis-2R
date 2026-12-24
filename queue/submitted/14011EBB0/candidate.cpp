// Iblis-Codex: UNITSND_PlayEventSound (0x004CBDE0, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct Storage_14006E5A0
{
    unsigned long long aWords[5];

    Storage_14006E5A0(Storage_14006E5A0& other);
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

inline Storage_14006E5A0::Storage_14006E5A0(Storage_14006E5A0& other)
{
    aWords[0] = 1;
    sub_000000014006E5A0(this, &other);
}
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490

// The handler held in a listener's storage: slot 0 destroys it, slot 1 calls it with the event.
class Handler_14006E4A0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};

// A listener: its handler, then a word kept with it.
struct Listener_14006E4A0
{
    Storage_14006E5A0 tHandler;             // 0x00
    unsigned long long n28;                 // 0x28

    Listener_14006E4A0(Listener_14006E4A0& other) : tHandler(other.tHandler), n28(other.n28)
    {
    }

    ~Listener_14006E4A0()
    {
        Handler_14006E4A0* pHandler = (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&tHandler);
        }
    }

    Handler_14006E4A0* Get()
    {
        return (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
    }

    void operator()(const void* pEvent)
    {
        if (Get())
            Get()->Invoke(pEvent);
    }
};

struct ListenerList_14006E4A0
{
    Listener_14006E4A0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct D2StatListStrc
{
    char pad00[0x1C];
    int dwFlags;                            // 0x1C
    int dwStateNo;                          // 0x20
    char pad24[0x68 - 0x24];
    D2StatListStrc* pNext;                  // 0x68
    char pad70[0x90 - 0x70];
    D2StatListStrc* first;                  // 0x90
    D2StatListStrc* second;                 // 0x98
};
struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char pad002[0x2C - 0x2];
    unsigned char nCharClass;               // 0x02C
    char pad02D[0x152 - 0x2D];
    short wStSound;                         // 0x152
    short wStSoundClass;                    // 0x154
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x40 - 0x10];
    int nSkillLevel;                        // 0x40
    char pad3C[8];
    int nOwnerGUID;                         // 0x4C
    char pad48[4];
    int bExcludeFromHighest;                // 0x54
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
struct Setting_0000000140093760;

extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern int g_0000000141C7D280;   // 0x0000000141C7D280
extern SoundInstance** g_0000000141D23060;   // 0x0000000141D23060
// iblis: differs the same object under the type this unit uses
extern unsigned long long g_0000000141D23068;   // 0x0000000141D23068
static int g_nTimedHintArgG;   // 0x0000000141DEAC98
static int g_nTimedHintEndTickF;   // 0x0000000141DEACAC
static int g_bTimedHintActive;   // 0x0000000141DEACC8
static int g_nTimedHintEndTickC;   // 0x0000000141DEACCC

// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline D2UnitStrc* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
int sub_000000014009AA70(const char* szName);   // 0x000000014009AA70
void* sub_00000001400F0180(int nSoundId, void* pUnit, unsigned int nDelay, int nFlags, bool b5);   // 0x00000001400F0180
// iblis: differs its result, the new sound's handle, and the delay are used here
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int BaseStat(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
// iblis: differs the same object, seen through the types this unit names
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object, seen through the types this unit names
bool sub_000000014011EB20(D2UnitStrc* pUnit);   // 0x000000014011EB20
// iblis: differs the same object, seen through the types this unit names
void sub_000000014024CFD0(D2UnitStrc* pUnit, int* pUnitType, int* pClassId, int* pMode);   // 0x000000014024CFD0
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_000000014011BA40(D2UnitStrc* pUnit);   // 0x000000014011BA40
// iblis: differs the same object, seen through the types this unit names
MonSoundsRecord* sub_000000014011BB00(D2UnitStrc* pUnit);   // 0x000000014011BB00
// iblis: differs the same object, seen through the types this unit names
int sub_000000014009BB70(int nSound, int bRoll);   // 0x000000014009BB70
int sub_000000014016E620(int nMax);   // 0x000000014016E620
int sub_0000000140193610(D2UnitStrc* pUnit, int nKind);   // 0x0000000140193610
Setting_0000000140093760* sub_0000000140098D50();   // 0x0000000140098D50
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the value its last call leaves is the setting, tested here
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
void UNITSND_PlayPlayerSpeech(D2UnitStrc* pUnit, unsigned short nEvent);   // 0x000000014011E210
// iblis: differs the unit and the event number, which the switch above compares as 16 bits

inline int GAME_GetTickCount()
{
    return g_0000000141D22448->nTick;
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
        sub_000000014024CFD0(pUnit, &nType, &nClassId, &nMode);
    return nType;
}
inline int UNITSND_GetTauntSound(D2UnitStrc* pUnit)
{
    MonSoundsRecord* pMonSoundsTxtRecord = sub_000000014011BB00(pUnit);
    if (!pMonSoundsTxtRecord)
        return 0;
    return pMonSoundsTxtRecord->nTaunt;
}
inline void UNITSND_PlayFleeSound(D2UnitStrc* pUnit)
{
    if (sub_000000014011BA40(pUnit) != 1)
        return;
    MonSoundsRecord* pMonSoundsTxtRecord = sub_000000014011BB00(pUnit);
    if (!pMonSoundsTxtRecord)
        return;
    if ((unsigned int)(GAME_GetTickCount() - g_0000000141C7D280) < 4)
        return;
    const int nDelay = sub_000000014016E620(3) + 6;
    sub_00000001400F0180(pMonSoundsTxtRecord->nFlee, pUnit, nDelay, 0, false);
    UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
    g_0000000141C7D280 = GAME_GetTickCount();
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
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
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
// 0x14006E4A0's body, inlined here.
inline void EVENTS_Notify(char* pTarget, const void* pEvent)
{
    if (!*(const char*)sub_0000000140244490())
        return;
    ListenerList_14006E4A0* pList = (ListenerList_14006E4A0*)pTarget;
    for (Listener_14006E4A0* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
    {
        Listener_14006E4A0 tListener(*pListener);
        tListener(pEvent);
    }
}

// Plays the sound of an event the server sent for a unit.
// 0x000000014011EBB0
void UNITSND_PlayEventSound(int nUnitId, unsigned char nUnitType, unsigned short nEvent)
{
    D2UnitStrc* pUnit = CLIENT_FindUnit(nUnitId, nUnitType);
    if (!pUnit)
        return;

    switch (nEvent)
    {
    case 97:
        sub_00000001400F0180(0x111B, pUnit, 0, 0, false);
        return;
    case 10:
    {
        int nSound = sub_000000014009AA70("npc_heal");
        if (nSound <= 0)
            nSound = 0xA71;
        void* const hSound = sub_00000001400F0180(nSound, pUnit, 0, 0, false);
        if (hSound)
            SOUNDINST_SetVolume(hSound, 0x78);
        return;
    }
    case 100:
        sub_00000001400F0180(0x9F9, pUnit, 0, 0, false);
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
        D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(nVersion, nSkillId);
        if (!pSkillsTxtRecord)
            return;
        if (pSkillsTxtRecord->wStSoundClass > 0 && pUnit->dwUnitType == 0 && pUnit->dwClassId == pSkillsTxtRecord->nCharClass)
            sub_00000001400F0180(pSkillsTxtRecord->wStSoundClass, pUnit, 0, 0, false);
        else if (pSkillsTxtRecord->wStSound > 0)
            sub_00000001400F0180(pSkillsTxtRecord->wStSound, pUnit, 0, 0, false);
        return;
    }
    case 91:
        sub_00000001400F0180(sub_000000014011EB20(pUnit) ? 0x1207 : 0x1211, pUnit, 0, 0, false);
        break;
    case 92:
        sub_00000001400F0180(sub_000000014011EB20(pUnit) ? 0x1204 : 0x1208, pUnit, 0, 0, false);
        break;
    case 93:
        sub_00000001400F0180(sub_000000014011EB20(pUnit) ? 0x1205 : 0x120B, pUnit, 0, 0, false);
        break;
    case 94:
        sub_00000001400F0180(sub_000000014011EB20(pUnit) ? 0x1206 : 0x120E, pUnit, 0, 0, false);
        break;
    case 16:
        if (sub_000000014011EB20(pUnit))
            sub_00000001400F0180(0x10C2, pUnit, 0, 0, false);
        return;
    case 17:
        if (UNITSND_GetUnitSndType(pUnit) == 1)
        {
            const int nSound = sub_000000014009BB70(UNITSND_GetTauntSound(pUnit), 1);
            sub_00000001400F0180(nSound, pUnit, 0, 1, false);
        }
        return;
    case 18:
        UNITSND_PlayFleeSound(pUnit);
        return;
    case 19:
    {
        const int nSound = sub_0000000140193610(pUnit, 1);
        const bool bMuted = sub_00000001407B2D20(sub_0000000140098D50()) == 0;
        D2UnitStrc* const pPlayer = sub_000000014006B290(g_PlayerIndex);
        sub_00000001400F0180(nSound, pPlayer, 0, 1, bMuted);
        return;
    }
    case 13:
        sub_00000001400F0180(0xA4A, pUnit, 0, 0, false);
        return;
    case 14:
        sub_00000001400F0180(0xA4B, pUnit, 0, 0, false);
        return;
    case 15:
        sub_00000001400F0180(0xA19, pUnit, 0, 0, false);
        return;
    case 99:
        SOUNDHDR_UpdateTimedHint(0x19, 1);
        return;
    case 98:
        sub_00000001400F0180(8, sub_000000014006B290(g_PlayerIndex), 0, 0, false);
        return;
    case 101:
    case 102:
    case 103:
    case 104:
        if ((*(char*)&g_0000000141C79046))
        {
            char* pRegistry = (char*)sub_0000000140244490();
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
