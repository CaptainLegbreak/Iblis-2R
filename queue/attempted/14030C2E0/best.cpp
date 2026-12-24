#include "D2Assert.h"
// Stores the share data a player's client sent: checks the unit is the client's own player, then copies the bytes
// into the client's share buffer and marks it as changed.
struct D2GameStrc;
struct D2UnitStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id);   // 0x000000014032BC80

struct Array_1400E8220
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
struct ByteArray_00000001400E81B0;
void* sub_00000001400E8220(Array_1400E8220* pArray, unsigned long long nRequired);   // 0x00000001400E8220
void sub_00000001400E81B0(ByteArray_00000001400E81B0* pArray, unsigned char* pNew);   // 0x00000001400E81B0
void sub_00000001400E8CF0(Array_1400E8220* pArray, const char& cValue);   // 0x00000001400E8CF0

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
    char pad514[0x49C];
    Array_1400E8220 tShareData;             // 0x9B0
    int bShareChanged;                      // 0x9C8
};

struct D2PlayerDataStrc
{
    char pad000[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

__forceinline D2UnitStrc* GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

inline void Reserve_14030C2E0(Array_1400E8220* pArray, unsigned long long nCapacity)
{
    if (nCapacity > pArray->nCapacity)
    {
        char* pNew = (char*)sub_00000001400E8220(pArray, nCapacity);
        sub_00000001400E81B0((ByteArray_00000001400E81B0*)pArray, (unsigned char*)pNew);
        pArray->bNotOwned = 0;
        pArray->pData = pNew;
    }
}

// 0x000000014030C2E0
int sub_000000014030C2E0(D2GameStrc* pGame, D2UnitStrc* pUnit, const char* pData, unsigned char nLength)
{
    D2ClientStrc* pClient;
    D2_ASSERT(pUnit && pUnit->dwUnitType == 0 && (pClient = pUnit->pPlayerData->pClient) != nullptr);
    D2_ASSERT(GetPlayer(pClient) == pUnit);
    Array_1400E8220* pShare = &pClient->tShareData;
    pShare->nCount = 0;
    Reserve_14030C2E0(pShare, nLength);
    for (const char* p = pData; p != pData + nLength; ++p)
        sub_00000001400E8CF0(pShare, *p);
    pClient->bShareChanged = 1;
    return 0;
}
