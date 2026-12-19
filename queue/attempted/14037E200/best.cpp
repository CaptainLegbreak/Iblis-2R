#include "D2Assert.h"
#include <intrin.h>

extern "C" unsigned char _rotr8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char _rotl8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotr8)
#pragma intrinsic(_rotl8)

struct D2UnitStrc
{
    char _unk0x00[0x8];
    unsigned int dwUnitId;              // 0x08
    char _unk0x0C[0x14C];
    D2UnitStrc* pListNext;              // 0x158
};

struct PlayerEntry_14037E200
{
    unsigned int nUnitGUID;             // 0x00
    PlayerEntry_14037E200* pNext;       // 0x08
};

struct Party_14037E200
{
    unsigned short nPartyId;            // 0x00
    PlayerEntry_14037E200* pPlayers;    // 0x08
    Party_14037E200* pNext;             // 0x10
};

struct PartyControl_14037E200
{
    char _unk0x00[0x8];
    Party_14037E200* pParties;          // 0x08
};

struct D2GameStrc
{
    char _unk0x00[0x5660];
    PartyControl_14037E200* pPartyControl;   // 0x5660
};

struct CodeRange_14037E200
{
    const char* pStart;
    unsigned long long nSize;
};

struct Check_14037E200
{
    char _unk0x00[0x11];
    unsigned char nTrap;                // 0x11
};

typedef void (*PartyCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

extern CodeRange_14037E200* g_0000000141D68230;   // 0x0000000141D68230
extern Check_14037E200* g_0000000141D68208;       // 0x0000000141D68208
constexpr unsigned char g_0000000141717CC8[16] = { 0x0C, 0x05, 0x09, 0x02, 0x08, 0x01, 0x06, 0x03, 0x0F, 0x0E, 0x04, 0x07, 0x0B, 0x0D, 0x0A, 0x00 };   // 0x0000000141717CC8
constexpr unsigned char g_0000000141717CE8[16] = { 0x0F, 0x05, 0x03, 0x07, 0x0A, 0x01, 0x06, 0x0B, 0x04, 0x02, 0x0E, 0x0C, 0x00, 0x0D, 0x09, 0x08 };   // 0x0000000141717CE8

constexpr unsigned char RotateRight3(unsigned char nValue) { return (unsigned char)((nValue >> 3) | (nValue << 5)); }
constexpr unsigned char RotateLeft3(unsigned char nValue) { return (unsigned char)((nValue << 3) | (nValue >> 5)); }

constexpr unsigned char EncodeConstant(unsigned char nValue)
{
    return (unsigned char)(g_0000000141717CC8[((unsigned long long)RotateLeft3(RotateRight3(nValue) ^ 0xC7) ^ 0xCE) >> 4] << 4)
        | g_0000000141717CC8[((unsigned long long)RotateLeft3(RotateRight3(nValue) ^ 0xC7) ^ 0xCE) & 0xF];
}

inline unsigned char EncodeByte(unsigned char nValue)
{
    unsigned long long nMixed = (unsigned char)_rotl8(_rotr8(nValue, 3) ^ 0xC7, 3) ^ 0xCEull;
    return (unsigned char)(g_0000000141717CC8[nMixed >> 4] << 4) | g_0000000141717CC8[nMixed & 0xF];
}

inline unsigned char DecodeByte(unsigned char nValue)
{
    unsigned char nMixed = (unsigned char)(g_0000000141717CE8[nValue >> 4] << 4) | g_0000000141717CE8[nValue & 0xF];
    return _rotl8(_rotr8(nMixed ^ 0xCE, 3) ^ 0xC7, 3);
}

// Defined here so the compiler knows which registers they leave alone, as the linker's whole-program optimisation did.
// 0x0000000140078480
static __declspec(noinline) void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}

// 0x0000000140078490
static __declspec(noinline) void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}

D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260

// Calls pfnCallback for every player unit in the party nPartyId, after checking that the callback lies in the
// game's own code.
// 0x000000014037E200
void sub_000000014037E200(D2GameStrc* pGame, unsigned short nPartyId, PartyCallback pfnCallback, void* pArg)
{
    unsigned char nState;
    if (!pfnCallback)
    {
        constexpr unsigned char nEncoded = EncodeConstant(0x69);
        nState = nEncoded;
    }
    else if (!g_0000000141D68230)
    {
        constexpr unsigned char nEncoded = EncodeConstant(0x68);
        nState = nEncoded;
    }
    else
    {
        const char* pCode = (const char*)pfnCallback;
        nState = EncodeByte(pCode < g_0000000141D68230->pStart + g_0000000141D68230->nSize && pCode >= g_0000000141D68230->pStart ? 0x69 : 0x68);
    }

    sub_0000000140078480(&nState);
    _subborrow_u8(_addcarry_u8(0, nState, 4, &nState), nState, 4, &nState);
    sub_0000000140078490(&nState);

    unsigned char nDecoded = DecodeByte(nState);
    if (nDecoded == g_0000000141D68208->nTrap)
    {
        __iso_volatile_load8((const volatile char*)nullptr);
    }

    D2_ASSERT(pGame->pPartyControl);

    for (Party_14037E200* pParty = pGame->pPartyControl->pParties; pParty; pParty = pParty->pNext)
    {
        if (pParty->nPartyId == nPartyId)
        {
            if (nPartyId == 0xFFFF)
            {
                return;
            }

            for (PlayerEntry_14037E200* pEntry = pParty->pPlayers; pEntry; pEntry = pEntry->pNext)
            {
                D2UnitStrc** ppBucket = sub_0000000140377260(0, pGame, pEntry->nUnitGUID);
                if (ppBucket)
                {
                    for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
                    {
                        if (pUnit->dwUnitId == pEntry->nUnitGUID)
                        {
                            pfnCallback(pGame, pUnit, pArg);
                            break;
                        }
                    }
                }
            }
            return;
        }
    }
}
