#include <stddef.h>
#include <stdint.h>
#include <string.h>

uint32_t sub_0000000140B6A270(const void* key, size_t length, uint32_t initval);   // 0x0000000140B6A270

extern const uint32_t g_00000001416A75D0[16];   // 0x00000001416A75D0

struct TokenSourceStrc
{
    uint64_t nSequence;
    uint32_t nValue;
};

// 0x0000000140B65140
bool sub_0000000140B65140(uint8_t* pToken, uint32_t nKey, const uint8_t* pId, const TokenSourceStrc* pSource, uint8_t nType)
{
    memset(pToken, 0, 0x1E);
    for (int i = 0; i < 16; ++i)
        pToken[15 - i] = pId[i];

    pToken[0x10] = (uint8_t)pSource->nValue;
    pToken[0x11] = (uint8_t)(pSource->nValue >> 8);
    pToken[0x12] = (uint8_t)(pSource->nValue >> 16);
    pToken[0x13] = (uint8_t)(pSource->nValue >> 24);
    pToken[0x14] = nType;
    pToken[0x15] = 0;

    uint64_t nSequence = pSource->nSequence;
    uint32_t nHash = sub_0000000140B6A270(pToken, 0x16, 0x3D6BE971);
    nKey = 0;
    pToken[0x16] = (uint8_t)nHash;
    nHash >>= 8;
    pToken[0x17] = (uint8_t)nHash;
    nHash >>= 8;
    pToken[0x18] = (uint8_t)nHash;
    pToken[0x19] = (uint8_t)(nHash >> 8);

    uint64_t nStart = nSequence + 0x1E;
    uint32_t nMask = (uint32_t)nStart ^ g_00000001416A75D0[nStart & 0xF];
    uint8_t aMask[4];
    aMask[0] = (uint8_t)nMask;
    aMask[1] = (uint8_t)(nMask >> 8);
    aMask[2] = (uint8_t)(nMask >> 16);
    aMask[3] = (uint8_t)(nMask >> 24);

    uint8_t* pKey = reinterpret_cast<uint8_t*>(&nKey);
    for (int i = 0; i < 0x1A; ++i)
        pKey[((uint32_t)nSequence + i) & 3] ^= pToken[i];

    for (int i = 0x1A; i < 0x1E; ++i)
    {
        uint32_t nIndex = (uint32_t)(nSequence + i) & 3;
        pToken[i] = aMask[nIndex] ^ pKey[nIndex];
    }
    return true;
}
