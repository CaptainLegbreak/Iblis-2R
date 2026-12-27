#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct Record_1400670E0
{
    char unk0x00[0x44];
    unsigned int nToken;                    // 0x44
    char unk0x48[0x1FC - 0x48];
};
struct Linked_140067150
{
    char unk0x00[0x6];
    unsigned char nFlags06;                  // 0x06
    char unk0x07[0x9];
    unsigned int nBaseWeapon;               // 0x10
    char unk0x14[0x128 - 0x14];
};
struct Record_14028E3A0
{
    char unk0x00[0x20];
    unsigned int nToken;                    // 0x20
};
Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(uint8_t nVersion, int nIndex);   // 0x0000000140067150
Record_14028E3A0* sub_000000014028E3A0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014028E3A0
int sub_000000014005FAE0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x000000014005FAE0
extern int g_0000000141C38C54;   // 0x0000000141C38C54
extern unsigned int g_0000000141C38C50;   // 0x0000000141C38C50

// Copies three characters of a token; a space becomes the end.
#define TOKEN_TO_STRING(szToken, tToken) \
    szToken[0] = ((char*)&tToken)[0] != ' ' ? ((char*)&tToken)[0] : 0; \
    szToken[1] = ((char*)&tToken)[1] != ' ' ? ((char*)&tToken)[1] : 0; \
    szToken[2] = ((char*)&tToken)[2] != ' ' ? ((char*)&tToken)[2] : 0; \
    szToken[3] = 0

// Builds the path of a monster's COF file from the tokens of the monster, its mode and its weapon class. Gives the
// weapon class back too.
// 0x00000001400CC030
void sub_00000001400CC030(uint8_t nVersion, void* pUnused, int nMonster, int nMode, unsigned int* pWeapon, void* pFirst, void* pSecond)
{
    Record_1400670E0* pMonster = sub_00000001400670E0(nVersion, nMonster);
    if (!pMonster)
        return;
    Linked_140067150* pStats2 = sub_0000000140067150(nVersion, nMonster);
    if (!pStats2)
        return;
    unsigned int nToken = pMonster->nToken;
    Record_14028E3A0* pMode = sub_000000014028E3A0(nVersion, nMode);
    D2_ASSERT(pMode);
    unsigned int nModeToken = pMode->nToken;
    if (nMode == 0 || nMode == 12)
    {
        if (pStats2->nFlags06 & 1)
            *pWeapon = pStats2->nBaseWeapon;
        else
            *pWeapon = 0x20687468;
    }
    else
        *pWeapon = pStats2->nBaseWeapon;
    if (nMode == g_0000000141C38C54)
        nModeToken = g_0000000141C38C50;
    char szWeapon[4];
    // The image builds the monster's token in the home slot of the unused second parameter. A local array of its own
    // gets a slot in the frame instead, so this writes to the parameter; the original source can't be known from that.
    char* const szMonster = (char*)&pUnused;
    TOKEN_TO_STRING(szWeapon, *pWeapon);
    TOKEN_TO_STRING(szMonster, nToken);
    char szMode[4];
    TOKEN_TO_STRING(szMode, nModeToken);
    sub_000000014005FAE0(pFirst, pSecond, "%s\\%s\\COF\\%s%s%s.COF", "data\\global\\monsters", szMonster, szMonster, szMode, szWeapon);
}
