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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the text is in the string's own buffer
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline String_140035890(const char* pText);
    __forceinline ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
inline unsigned long long TextLength(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
__forceinline String_140035890::String_140035890(const char* pText)
{
    sub_000000014005CDA0(this, pText, TextLength(pText));
}

// The same with a buffer of 0x9A characters.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    __forceinline String_140069D50()
    {
        nSize = 0;
        aBuffer[0] = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000009Aull;
        ((String_140035890*)this)->reserve(0);
        pData[0] = 0;
        nSize = 0;
    }
    __forceinline ~String_140069D50()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        sub_0000000140069E00(this, pText, nLength);
    }
};
struct StringView_1401EB9D0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    StringView_1401EB9D0(const char* p, unsigned long long n) : pText(p), nLength(n) {}
};
struct Optional_140C16070
{
    void* pValue;                           // 0x00
    bool bHas;                              // 0x08

    Optional_140C16070() : bHas(false) {}
    explicit Optional_140C16070(void* p)
    {
        bHas = true;
        pValue = p;
    }
};
// A string that may be missing. Its destructor tests the capacity as a signed number.
struct OptionalString_140C16070
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18
    bool bHas;                              // 0x28

    __forceinline explicit OptionalString_140C16070(const String_140035890& tText)
    {
        bHas = true;
        sub_000000014005CDA0((String_140035890*)this, tText.pData, tText.nSize);
    }
    __forceinline ~OptionalString_140C16070()
    {
        if (bHas && nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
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
struct Record_1400AB780
{
    char unk0x00[0x32];
    char szFile[0xBB - 0x32];               // 0x32
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)
struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};
struct Settings_077F30
{
    char aPad00[0x14];
    unsigned int nTick;                     // 0x14
};
struct Message_1407363E0
{
    char pad00[0x48];
    int nKind;                              // 0x48
};
struct Msg_0000000140733420;

extern D2UnitSndPlayerStrc* const g_0000000141619940[8];   // 0x0000000141619940
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_00000001419E7320[];   // 0x00000001419E7320
static unsigned int g_0000000141D6C490;   // 0x0000000141D6C490
static int g_0000000141D6C494;   // 0x0000000141D6C494

D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int sub_00000001400AC8F0(int nSound, int bRoll);   // 0x00000001400AC8F0
void* sub_000000014010DA40(void* pUnit, int nUnk);   // 0x000000014010DA40
// iblis: differs the same object under the type this unit uses
void* sub_000000014010F530(int nSoundId, void* pUnit, unsigned int nDelay, int nFlags, bool b5);   // 0x000000014010F530
// iblis: differs its result, the new sound's handle, and the delay are used here
void sub_000000014010E3D0(const char* szPath, void* pName);   // 0x000000014010E3D0
const char* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
char* sub_00000001400E99F0(D2UnitStrc* pUnit);   // 0x00000001400E99F0
void* sub_00000001400E9AC0(D2UnitStrc* pUnit);   // 0x00000001400E9AC0
struct Chat_140C12500
{
    void sub_0000000140C16190(void* pSecond, Optional_140C16070* pThird, OptionalString_140C16070* pText,
        Optional_140C16070* pFourth, Optional_140C16070* pFifth, Optional_140C16070* pSixth, void* pSeventh, bool bFlag);   // 0x0000000140C16190
};
struct Registry_140C062C0
{
    char _unk0x0[0x50BAC0];
    Chat_140C12500 tChat;                   // 0x50BAC0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_000000014014D100(int nSoundId, int nDelayA, int nDelayC, unsigned int nIndex, int nArgE, int nDelayF, int nArgG);   // 0x000000014014D100
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
char* sub_0000000140C84210();   // 0x0000000140C84210
Message_1407363E0* sub_00000001401448F0(void* pQueue);   // 0x00000001401448F0
Msg_0000000140733420* sub_0000000140140D30(Message_1407363E0* pMessage);   // 0x0000000140140D30
void sub_0000000140C99B90(Msg_0000000140733420* pState, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x0000000140C99B90
void sub_0000000140C95A90(unsigned long long nIndex);   // 0x0000000140C95A90

inline unsigned int GAME_GetTickCount()
{
    return g_0000000141E11688->nTick;
}
inline D2UnitSndPlayerStrc* UNITSND_GetPlayerSoundRecord(unsigned int nClassId)
{
    if (nClassId == 0xFFFFFFFF)
        return nullptr;
    D2_ASSERT(nClassId < 8);
    return g_0000000141619940[nClassId];
}
inline int CUNIT_IsPlayerDeadOrMissing()
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    return !pPlayer || pPlayer->mode == 0x11;
}
inline Record_1400AB780* SOUNDHDR_GetRecord(int nIndex)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_1400AB780* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141D6826A))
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
inline const char* D2LANG_GetString(const String_140069D50& tName)
{
    StringView_1401EB9D0 tKey(tName.pData, tName.nSize);
    return sub_00000001404C3C50(&tKey);
}
inline void UNITSND_SendEmote(D2UnitStrc* pUnit, String_140069D50& tName)
{
    String_140035890 tText(D2LANG_GetString(tName));
    String_140035890 tPlayerName(sub_00000001400E99F0(pUnit));
    void* pRoster = sub_00000001400E9AC0(pUnit);
    Chat_140C12500& tChat = sub_0000000140C062C0()->tChat;
    tChat.sub_0000000140C16190(g_00000001419E7320, &Optional_140C16070(pRoster), &OptionalString_140C16070(tPlayerName),
        &Optional_140C16070(), &Optional_140C16070(), &Optional_140C16070(), &tText, true);
}

// Plays what a player's unit says: an emote with its line in the chat, a hint with its text, or an ordinary phrase.
// 0x0000000140143630
void UNITSND_PlayPlayerSpeech(D2UnitStrc* pUnit, unsigned short nStringId)
{
    D2UnitSndPlayerStrc* pRecord = UNITSND_GetPlayerSoundRecord(pUnit ? pUnit->dwClassId : -1);
    if (!pRecord)
        return;

    int nId = nStringId;
    int nSoundId = 0;
    D2UnitStrc* pSoundUnit = pUnit;
    if (pUnit == sub_0000000140073B10(g_PlayerIndex) && CUNIT_IsPlayerDeadOrMissing())
        return;

    if (nId >= 0x1A && nId <= 0x27)
    {
        const int nEmote = pRecord->anEventSounds[6] + 2 * (nId - 0x1A);
        String_140069D50 tName;
        if (nId <= 0x21)
        {
            const int nSound = sub_00000001400AC8F0(nEmote, 1);
            if (!sub_000000014010DA40(pUnit, 0))
                sub_000000014010F530(nSound, pUnit, 0, 1, true);
            sub_000000014010E3D0(SOUNDHDR_GetRecord(nSound)->szFile, &tName);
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
            sub_000000014014D100(0x1250, 0x0, 0x12C, 1, nHintSound, 0xFA, 1);
            return;
        }
        if (nId == 0x29)
        {
            sub_000000014014D100(0x124E, 0x1DB, 0x320, 1, nHintSound, 0x20D, 1);
            return;
        }
        if (nId == 0x2C)
        {
            sub_000000014014D100(0x0, 0x0, 0x5DC, 0, nHintSound, 0x0, 0);
            return;
        }
        if (nId == 0x28)
        {
            sub_000000014014D100(0x124D, 0x0, 0x1DB, 0, nHintSound, 0x1A9, 1);
            return;
        }
        if (nId == 0x39)
        {
            sub_000000014014D100(0x1255, 0x1DB, 0x44C, 1, nHintSound, 0x20D, 1);
            return;
        }
        if (nId == 0x3B)
        {
            sub_000000014014D100(0x1256, 0x0, 0x1A9, 1, nHintSound, 0x177, 1);
            return;
        }
        if (nId == 0x49)
        {
            sub_000000014014D100(0x1254, 0x0, 0x1A9, 0, nHintSound, 0x177, 1);
            return;
        }
        if (nId == 0x52)
        {
            sub_000000014014D100(0x1257, 0x0, 0x1DB, 0, nHintSound, 0x145, 1);
            return;
        }
        if (nId == 0x57)
        {
            sub_000000014014D100(0x125A, 0x0, 0x1F4, 1, nHintSound, 0x1DB, 1);
            return;
        }
        if (nId == 0x59)
        {
            sub_000000014014D100(0x1259, 0x0, 0x226, 1, nHintSound, 0x190, 1);
            return;
        }
        if (nId == 0x5A)
        {
            sub_000000014014D100(0x1258, 0x0, 0x20D, 1, nHintSound, 0x1A9, 1);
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
        sub_000000014010F530(nHintSound, pUnit, nDelay, 0, false);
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
            D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
            if (pPlayer)
            {
                for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(sub_000000014027D6D0(pPlayer)); pItem; pItem = INVENTORY_GetNextItem(pItem))
                {
                    if (ITEMS_GetInvPage(pItem) == 3)
                    {
                        Message_1407363E0* pMessage = sub_00000001401448F0(sub_0000000140C84210() + 0x17F8);
                        sub_0000000140C99B90(sub_0000000140140D30(pMessage), pUnit, pItem);
                        pMessage->nKind = 2;
                        sub_0000000140C95A90(0x19);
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

    if (bCheckRepeat && sub_000000014010DA40(pUnit, 0))
        return;

    if (!nSoundId)
        return;

    if (bCheckRepeat)
    {
        const unsigned int nTick = GAME_GetTickCount();
        if (nSoundId == g_0000000141D6C494 && nTick - g_0000000141D6C490 < 0x4B)
            return;
        g_0000000141D6C490 = nTick;
        g_0000000141D6C494 = nSoundId;
    }

    const int nSound = sub_00000001400AC8F0(nSoundId, 1);
    sub_000000014010F530(nSound, pSoundUnit, 0, 1, false);
}
