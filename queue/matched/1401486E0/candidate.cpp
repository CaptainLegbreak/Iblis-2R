// Opens the dialog of a character that lets itself be interrupted: its name in small letters, a greeting and a way out.
#include "D2Assert.h"
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void*, const void*, unsigned long long);   // 0x00000001414E2EA0

// One line of a dialog.
struct DialogLine_140164DD0
{
    char szText[0x78];                      // 0x00
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    void* pfnAction;                        // 0x80
    int n88;                                // 0x88
};
struct Request_140164DD0
{
    char pad00[0x18];
    int nActions;                           // 0x18
    int nLines;                             // 0x1C
    char pad20[0x10];
    DialogLine_140164DD0 aLines[10];        // 0x30
};
Request_140164DD0* sub_0000000140164DD0(int nX, int nY, void* pfnCancel, void* pArg4, int nFlag);   // 0x0000000140164DD0
// iblis: differs it returns the dialog that it opens
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8

inline const char* GetText(unsigned short wKey)
{
    return static_cast<const char*>(sub_0000000140477C70(wKey, g_00000001419018F8));
}
// Copies as much of a text as fits, and ends it.
__forceinline void CopyText(char* szOut, const char* szText, unsigned long long nMax)
{
    const unsigned long long nText = strlen(szText);
    const unsigned long long nLength = nText < nMax ? nText : nMax;
    memcpy(szOut, szText, nLength);
    szOut[nLength] = 0;
}
// Adds a line to a dialog; a line with an action can be chosen.
__forceinline void AddLine(Request_140164DD0* pDialog, const char* szText, int n7C, int n78, void* pfnAction, int bAction)
{
    const int n = pDialog->nLines++;
    pDialog->aLines[n].n78 = n78;
    pDialog->aLines[n].n7C = n7C;
    pDialog->aLines[n].pfnAction = pfnAction;
    pDialog->aLines[n].n88 = bAction;
    CopyText(pDialog->aLines[n].szText, szText, 0x77);
    pDialog->aLines[n].szText[0x77] = 0;
    if (bAction)
        ++pDialog->nActions;
}

struct Seed
{
    unsigned int low;                      // 0x00
    unsigned int high;                     // 0x04
};
struct Unit
{
    char pad00[0x28];
    Seed pSeed;                             // 0x28
};
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
inline Unit* GetNpc()
{
    return g_0000000141DEBCF0 ? CLIENT_FindUnit(g_0000000141DEBCEC, 1) : nullptr;
}
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
bool sub_0000000140144A60(D2CoordStrc* pCoords);   // 0x0000000140144A60
// Opens an empty dialog over the character that the player talks to.
__forceinline Request_140164DD0* OpenAtCharacter(void* pfnCancel, void* pArg4)
{
    D2CoordStrc tAt = {};
    sub_0000000140144A60(&tAt);
    return sub_0000000140164DD0(tAt.nX, tAt.nY, pfnCancel, pArg4, 0);
}

// Internal linkage, as the game's link sees it: no pointer leads to this global, so it can be read before a store through one.
static int g_PlayerIndex;   // 0x0000000141DD2314
// non-original: an assignment, so that the compiler doesn't take the global for a constant
void SetPlayer_1401486E0(int nIndex) { g_PlayerIndex = nIndex; }
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern void* g_0000000141DEBD60;   // 0x0000000141DEBD60
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct D2UnitStrc;
void* CUNIT_GetUnitName(D2UnitStrc* pUnit);   // 0x000000014006C9C0
void sub_000000014014DB10(int);   // 0x000000014014DB10
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
bool sub_0000000140147B00(void* pUnused);   // 0x0000000140147B00
bool CancelTalk(void* pUnused);   // 0x0000000140147B00
bool sub_0000000140147BA0(void* pUnused);   // 0x0000000140147BA0

inline Request_140164DD0* GetDialog() { return static_cast<Request_140164DD0*>(g_0000000141DEBD60); }
inline Seed* UNITS_GetSeed(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}
inline unsigned int SEED_Roll(Seed* pSeed)
{
    const unsigned long long n = pSeed->low * 0x6AC690C5ull + pSeed->high;
    pSeed->low = static_cast<unsigned int>(n);
    pSeed->high = static_cast<unsigned int>(n >> 32);
    return static_cast<unsigned int>(n);
}
inline unsigned int SEED_RollLimited(Seed* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    const unsigned int n = (unsigned int)SEED_Roll(pSeed);
    return (nMax - 1) & nMax ? n % nMax : n & (nMax - 1);
}
inline unsigned int ToLower(unsigned int c)
{
    return (unsigned char)(c - 'A') <= 0x19 ? (unsigned char)(c + 0x20) : c;
}
#define ToLower(x) ToLower((unsigned char)(x))
__forceinline void CloseTalk()
{
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
}

// 0x00000001401486E0
void sub_00000001401486E0()
{
    if (!GetNpc())
    {
        CloseTalk();
        return;
    }
    g_0000000141DEBD60 = OpenAtCharacter(sub_0000000140147B00, CancelTalk);
    char szName[80];
    CopyText(szName, static_cast<const char*>(CUNIT_GetUnitName(reinterpret_cast<D2UnitStrc*>(GetNpc()))), sizeof(szName) - 1);
    const unsigned long long nLength = strlen(szName);
    for (unsigned long long i = 0; i < nLength; ++i)
        szName[i] = ToLower(szName[i]);
    AddLine(GetDialog(), szName, 4, 1, nullptr, 0);
    g_0000000141DEBC34 = 1;
    const unsigned short anGreetings[5] = { 0xD3A, 0xD3B, 0xD3C, 0xD3D, 0xD3E };
    const unsigned short nCount = 5;
    const unsigned short nGreeting = anGreetings[SEED_RollLimited(UNITS_GetSeed(sub_000000014006B290(g_PlayerIndex)), nCount)];
    const char* szText = GetText(nGreeting);
    AddLine(GetDialog(), szText, 0, 1, sub_0000000140147BA0, 1);
    szText = GetText(0x102E);
    AddLine(GetDialog(), szText, 0, 1, sub_0000000140147B00, 1);
}
