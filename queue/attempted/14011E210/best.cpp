// Iblis-Codex: UNITSND_PlayPlayerSpeech (0x004CB9C0, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the text is in the string's own buffer
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline String_1400357E0(const char* pText);
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
inline unsigned long long TextLength(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText)
{
    sub_000000014005CDB0(this, pText, TextLength(pText));
}

// The same with a buffer of 0x9A characters.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    __forceinline String_140064800()
    {
        nSize = 0;
        aBuffer[0] = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000009Aull;
        ((String_1400357E0*)this)->reserve(0);
        pData[0] = 0;
        nSize = 0;
    }
    __forceinline ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        sub_00000001400648B0(this, pText, nLength);
    }
};
struct StringView_1401A9400
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    StringView_1401A9400(const char* p, unsigned long long n) : pText(p), nLength(n) {}
};
struct Optional_140B9B3B0
{
    void* pValue;                           // 0x00
    bool bHas;                              // 0x08

    Optional_140B9B3B0() : bHas(false) {}
    explicit Optional_140B9B3B0(void* p)
    {
        bHas = true;
        pValue = p;
    }
};
// A string that may be missing. Its destructor tests the capacity as a signed number.
struct OptionalString_140B9B3B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18
    bool bHas;                              // 0x28

    __forceinline explicit OptionalString_140B9B3B0(const String_1400357E0& tText)
    {
        bHas = true;
        sub_000000014005CDB0((String_1400357E0*)this, tText.pData, tText.nSize);
    }
    __forceinline ~OptionalString_140B9B3B0()
    {
        if (bHas && nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct D2UnitStrc;
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char pad04[0x10 - 4];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct D2ItemExtraDataStrc
{
    char pad00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char pad00[0x55];
    unsigned char nInvPage;                 // 0x55
    char pad56[0xA0 - 0x56];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
};
struct D2UnitSndPlayerStrc
{
    int nGetHitSound;                       // 0x00
    int nDeathSound;                        // 0x04
    int anEventSounds[8];                   // 0x08
};
#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0x32];
    char szFile[0xBB - 0x32];               // 0x32
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)
struct DataTables_14009AA00
{
    char unk0x00[0x518];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
};
struct Settings_077F30
{
    char aPad00[0x14];
    unsigned int nTick;                     // 0x14
};
struct Message_1406C66E0
{
    char pad00[0x48];
    int nKind;                              // 0x48
};
struct Msg_00000001406C3720;

extern D2UnitSndPlayerStrc* const g_000000014156BAD0[8];   // 0x000000014156BAD0
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_00000001418F82C0[];   // 0x00000001418F82C0
static unsigned int g_0000000141C7D284;   // 0x0000000141C7D284
static int g_0000000141C7D288;   // 0x0000000141C7D288

D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
int sub_000000014009BB70(int nSound, int bRoll);   // 0x000000014009BB70
void* sub_00000001400EE680(void* pUnit, int nUnk);   // 0x00000001400EE680
// iblis: differs the same object under the type this unit uses
void* sub_00000001400F0180(int nSoundId, void* pUnit, unsigned int nDelay, int nFlags, bool b5);   // 0x00000001400F0180
// iblis: differs its result, the new sound's handle, and the delay are used here
void sub_00000001400EF010(const char* szPath, void* pName);   // 0x00000001400EF010
const char* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
char* sub_00000001400D2000(D2UnitStrc* pUnit);   // 0x00000001400D2000
void* sub_00000001400D20D0(D2UnitStrc* pUnit);   // 0x00000001400D20D0
struct Chat_140B97840
{
    void sub_0000000140B9B4C0(void* pSecond, Optional_140B9B3B0* pThird, OptionalString_140B9B3B0* pText,
        Optional_140B9B3B0* pFourth, Optional_140B9B3B0* pFifth, Optional_140B9B3B0* pSixth, void* pSeventh, bool bFlag);   // 0x0000000140B9B4C0
};
struct Registry_140B8B7B0
{
    char _unk0x0[0x50BAC0];
    Chat_140B97840 tChat;                   // 0x50BAC0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140121E70(int nSoundId, int nDelayA, int nDelayC, unsigned int nIndex, int nArgE, int nDelayF, int nArgG);   // 0x0000000140121E70
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
char* sub_0000000140C088E0();   // 0x0000000140C088E0
Message_1406C66E0* sub_000000014011F4F0(void* pQueue);   // 0x000000014011F4F0
Msg_00000001406C3720* sub_000000014011B910(Message_1406C66E0* pMessage);   // 0x000000014011B910
void sub_0000000140C1E090(Msg_00000001406C3720* pState, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x0000000140C1E090
void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160

inline unsigned int GAME_GetTickCount()
{
    return g_0000000141D22448->nTick;
}
inline D2UnitSndPlayerStrc* UNITSND_GetPlayerSoundRecord(unsigned int nClassId)
{
    if (nClassId == 0xFFFFFFFF)
        return nullptr;
    D2_ASSERT(nClassId < 8);
    return g_000000014156BAD0[nClassId];
}
inline int CUNIT_IsPlayerDeadOrMissing()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    return !pPlayer || pPlayer->mode == 0x11;
}
inline Record_14009AA00* SOUNDHDR_GetRecord(int nIndex)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_14009AA00* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141C79046))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType == 4 ? pItem : nullptr;
}
inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return 0xFF;
    return pItem->pItemData->nInvPage;
}
inline D2ItemExtraDataStrc* ITEMS_GetExtraData(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    if (!pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tExtraData;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    D2ItemExtraDataStrc* pExtraData = ITEMS_GetExtraData(pItem);
    return pExtraData ? pExtraData->pNextItem : nullptr;
}
inline const char* D2LANG_GetString(const String_140064800& tName)
{
    StringView_1401A9400 tKey(tName.pData, tName.nSize);
    return sub_0000000140477D70(&tKey);
}
inline void UNITSND_SendEmote(D2UnitStrc* pUnit, String_140064800& tName)
{
    String_1400357E0 tText(D2LANG_GetString(tName));
    String_1400357E0 tPlayerName(sub_00000001400D2000(pUnit));
    void* pRoster = sub_00000001400D20D0(pUnit);
    Chat_140B97840& tChat = sub_0000000140B8B7B0()->tChat;
    tChat.sub_0000000140B9B4C0(g_00000001418F82C0, &Optional_140B9B3B0(pRoster), &OptionalString_140B9B3B0(tPlayerName),
        &Optional_140B9B3B0(), &Optional_140B9B3B0(), &Optional_140B9B3B0(), &tText, true);
}

// Plays what a player's unit says: an emote with its line in the chat, a hint with its text, or an ordinary phrase.
// 0x000000014011E210
void UNITSND_PlayPlayerSpeech(D2UnitStrc* pUnit, unsigned short nStringId)
{
    D2UnitSndPlayerStrc* pRecord = UNITSND_GetPlayerSoundRecord(pUnit ? pUnit->dwClassId : -1);
    if (!pRecord)
        return;

    int nId = nStringId;
    int nSoundId = 0;
    D2UnitStrc* pSoundUnit = pUnit;
    if (pUnit == sub_000000014006B290(g_PlayerIndex) && CUNIT_IsPlayerDeadOrMissing())
        return;

    if (nId >= 0x1A && nId <= 0x27)
    {
        const int nEmote = pRecord->anEventSounds[6] + 2 * (nId - 0x1A);
        String_140064800 tName;
        if (nId <= 0x21)
        {
            const int nSound = sub_000000014009BB70(nEmote, 1);
            if (!sub_00000001400EE680(pUnit, 0))
                sub_00000001400F0180(nSound, pUnit, 0, 1, true);
            sub_00000001400EF010(SOUNDHDR_GetRecord(nSound)->szFile, &tName);
        }
        else
        {
            switch (nId)
            {
            case 0x22: tName.Assign("EmoteNotEnough", 0xE); break;
            case 0x23: tName.Assign("EmoteNeedToTP", 0xD); break;
            case 0x24: tName.Assign("EmoteBagFull", 0xC); break;
            case 0x25: tName.Assign("EmoteNeedThat", 0xD); break;
            case 0x26: tName.Assign("EmoteSelling", 0xC); break;
            case 0x27: tName.Assign("EmoteGG", 7); break;
            }
        }
        if (tName.nSize && pUnit->dwUnitType == 0)
            UNITSND_SendEmote(pUnit, tName);
        return;
    }

    if (nId >= 0x28 && nId <= 0x5A)
    {
        int nHintSound = pRecord->anEventSounds[7] + nId - 0x28;
        if (nId == 0x2A)
        {
            sub_0000000140121E70(0x1250, 0x0, 0x12C, 1, nHintSound, 0xFA, 1);
            return;
        }
        if (nId == 0x29)
        {
            sub_0000000140121E70(0x124E, 0x1DB, 0x320, 1, nHintSound, 0x20D, 1);
            return;
        }
        if (nId == 0x2C)
        {
            sub_0000000140121E70(0x0, 0x0, 0x5DC, 0, nHintSound, 0x0, 0);
            return;
        }
        if (nId == 0x28)
        {
            sub_0000000140121E70(0x124D, 0x0, 0x1DB, 0, nHintSound, 0x1A9, 1);
            return;
        }
        if (nId == 0x39)
        {
            sub_0000000140121E70(0x1255, 0x1DB, 0x44C, 1, nHintSound, 0x20D, 1);
            return;
        }
        if (nId == 0x3B)
        {
            sub_0000000140121E70(0x1256, 0x0, 0x1A9, 1, nHintSound, 0x177, 1);
            return;
        }
        if (nId == 0x49)
        {
            sub_0000000140121E70(0x1254, 0x0, 0x1A9, 0, nHintSound, 0x177, 1);
            return;
        }
        if (nId == 0x52)
        {
            sub_0000000140121E70(0x1257, 0x0, 0x1DB, 0, nHintSound, 0x145, 1);
            return;
        }
        if (nId == 0x57)
        {
            sub_0000000140121E70(0x125A, 0x0, 0x1F4, 1, nHintSound, 0x1DB, 1);
            return;
        }
        if (nId == 0x59)
        {
            sub_0000000140121E70(0x1259, 0x0, 0x226, 1, nHintSound, 0x190, 1);
            return;
        }
        if (nId == 0x5A)
        {
            sub_0000000140121E70(0x1258, 0x0, 0x20D, 1, nHintSound, 0x1A9, 1);
            return;
        }

        int nDelay;
        switch (nId)
        {
        case 0x2D:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x35:
        case 0x36:
        case 0x3E:
        case 0x3F:
            nDelay = 0;
            break;
        default:
            nDelay = 0xC;
            break;
        }
        sub_00000001400F0180(nHintSound, pUnit, nDelay, 0, false);
        return;
    }

    int bCheckRepeat = 0;
    switch (nId)
    {
    case 0x14: nSoundId = pRecord->anEventSounds[0]; bCheckRepeat = 1; break;
    case 0x16: nSoundId = pRecord->anEventSounds[1]; bCheckRepeat = 1; break;
    case 0x17: nSoundId = pRecord->anEventSounds[2]; bCheckRepeat = 1; break;
    case 0x18: nSoundId = pRecord->anEventSounds[3]; bCheckRepeat = 1; break;
    case 0x15: nSoundId = pRecord->anEventSounds[4]; bCheckRepeat = 1; break;
    case 0x19: nSoundId = pRecord->anEventSounds[5]; bCheckRepeat = 1; break;
    case 1: nSoundId = 0xEB; break;
    case 2: nSoundId = 7; pSoundUnit = nullptr; break;
    case 3: nSoundId = 0xA; pSoundUnit = nullptr; break;
    case 4:
        nSoundId = 0xB;
        pSoundUnit = nullptr;
        {
            D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
            if (pPlayer)
            {
                for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(sub_0000000140236970(pPlayer)); pItem; pItem = INVENTORY_GetNextItem(pItem))
                {
                    if (ITEMS_GetInvPage(pItem) == 3)
                    {
                        Message_1406C66E0* pMessage = sub_000000014011F4F0(sub_0000000140C088E0() + 0x17F8);
                        sub_0000000140C1E090(sub_000000014011B910(pMessage), pUnit, pItem);
                        pMessage->nKind = 2;
                        sub_0000000140C1A160(0x19);
                        break;
                    }
                }
            }
        }
        break;
    case 5: nSoundId = 0xC; pSoundUnit = nullptr; break;
    case 6: nSoundId = 0xD; pSoundUnit = nullptr; break;
    case 7: nSoundId = 0x8B6; break;
    case 8: nSoundId = 0x8B7; break;
    case 9: nSoundId = 9; break;
    case 11: nSoundId = 0xE4; break;
    }

    if (bCheckRepeat && sub_00000001400EE680(pUnit, 0))
        return;

    if (!nSoundId)
        return;

    if (bCheckRepeat)
    {
        const unsigned int nTick = GAME_GetTickCount();
        if (nSoundId == g_0000000141C7D288 && nTick - g_0000000141C7D284 < 0x4B)
            return;
        g_0000000141C7D284 = nTick;
        g_0000000141C7D288 = nSoundId;
    }

    const int nSound = sub_000000014009BB70(nSoundId, 1);
    sub_00000001400F0180(nSound, pSoundUnit, 0, 1, false);
}
