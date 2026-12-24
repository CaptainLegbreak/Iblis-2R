// MD5 block transform: mixes one 64-byte block into the running state with the four table-driven rounds.
#include <stdlib.h>

struct Md5State_140B515C0
{
    char _unk0x00[0x8];
    unsigned int aState[4];                            // +0x08
};

extern const unsigned char g_00000001415C3550[64];   // 0x00000001415C3550
extern const unsigned char g_00000001415C3510[64];   // 0x00000001415C3510
extern const unsigned int g_00000001416A9400[64];    // 0x00000001416A9400

// 0x0000000140B515C0
void sub_0000000140B515C0(Md5State_140B515C0* pState, const unsigned int* pBlock)
{
    unsigned int aWords[16];
    for (int i = 0; i < 16; ++i)
    {
        const unsigned char* pBytes = (const unsigned char*)&pBlock[i];
        aWords[i] = pBytes[0] | (pBytes[1] << 8) | (pBytes[2] << 16) | (pBytes[3] << 24);
    }

    unsigned int a = pState->aState[0];
    unsigned int b = pState->aState[1];
    unsigned int c = pState->aState[2];
    unsigned int d = pState->aState[3];

    for (int nRound = 0; nRound < 4; ++nRound)
    {
        for (int j = 0; j < 16; ++j)
        {
            const int i = nRound * 16 + j;
            unsigned int f;
            switch (nRound)
            {
            case 0:
                f = d ^ (b & (c ^ d));
                break;
            case 1:
                f = c ^ (d & (b ^ c));
                break;
            case 2:
                f = b ^ c ^ d;
                break;
            default:
                f = c ^ (b | ~d);
                break;
            }
            const unsigned int t = aWords[g_00000001415C3550[i]] + f + g_00000001416A9400[i] + a;
            a = d;
            d = c;
            c = b;
            b += _rotl(t, g_00000001415C3510[i]);
        }
    }

    pState->aState[0] += a;
    pState->aState[1] += b;
    pState->aState[2] += c;
    pState->aState[3] += d;
}
