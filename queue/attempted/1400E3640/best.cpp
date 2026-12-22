#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct Record_14006CAE0
{
    char unk0x00[0x44];
    unsigned int nToken;                    // 0x44
    char unk0x48[0x1FC - 0x48];
};
struct Linked_14006CB50
{
    char unk0x00[0x6];
    unsigned char nFlags6;                  // 0x06
    char unk0x07[0x9];
    unsigned int nBaseWeapon;               // 0x10
    char unk0x14[0x128 - 0x14];
};
struct Record_1402D6080
{
    char unk0x00[0x20];
    unsigned int nToken;                    // 0x20
};
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0
Linked_14006CB50* sub_000000014006CB50(uint8_t nVersion, int nIndex);   // 0x000000014006CB50
Record_1402D6080* sub_00000001402D6080(uint8_t nVersion, uint32_t nIndex);   // 0x00000001402D6080
int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400649E0
extern int g_0000000141D27E64;   // 0x0000000141D27E64
extern unsigned int g_0000000141D27E60;   // 0x0000000141D27E60

static __forceinline char TokenChar(char c)
{
    if (c == ' ')
        c = 0;
    return c;
}
static __forceinline void TokenToString(const unsigned int& nToken, char* szToken)
{
    const char* p = (const char*)&nToken;
    szToken[0] = TokenChar(p[0]);
    szToken[1] = TokenChar(p[1]);
    szToken[2] = TokenChar(p[2]);
    szToken[3] = 0;
}

// 0x00000001400E3640
void sub_00000001400E3640(uint8_t nVersion, void* pUnused, int nMonster, int nMode, unsigned int* pWeapon, void* pFirst, void* pSecond)
{
    Record_14006CAE0* pMonster = sub_000000014006CAE0(nVersion, nMonster);
    if (!pMonster)
        return;
    Linked_14006CB50* pStats2 = sub_000000014006CB50(nVersion, nMonster);
    if (!pStats2)
        return;
    const unsigned int nToken = pMonster->nToken;
    Record_1402D6080* pMode = sub_00000001402D6080(nVersion, nMode);
    D2_ASSERT(pMode);
    unsigned int nModeToken = pMode->nToken;
    if ((nMode == 0 || nMode == 12) && !(pStats2->nFlags6 & 1))
        *pWeapon = 0x20687468;
    else
        *pWeapon = pStats2->nBaseWeapon;
    if (nMode == g_0000000141D27E64)
        nModeToken = g_0000000141D27E60;
    char szWeapon[4];
    TokenToString(*pWeapon, szWeapon);
    char* szMonster = (char*)&pUnused;
    TokenToString(nToken, szMonster);
    char szMode[4];
    TokenToString(nModeToken, szMode);
    sub_00000001400649E0(pFirst, pSecond, "%s\\%s\\COF\\%s%s%s.COF", "data\\global\\monsters", szMonster, szMonster, szMode, szWeapon);
}
