#pragma pack(push, 1)
struct Codec_1414B10F0
{
    char pad00[6];
    int n06;                            // 0x06
    unsigned char a0A[3];               // 0x0A
    char pad0D[0x18 - 0x0D];
    int nVersion;                       // 0x18
    char pad1C[0x64 - 0x1C];
    int n64;                            // 0x64
    char pad68[0x23E8 - 0x68];
    unsigned char aFirst[3];            // 0x23E8
    char pad23EB;
    unsigned char aSecond[3];           // 0x23EC
    char pad23EF;
    unsigned char nThirdA;              // 0x23F0
    unsigned char nThirdB;              // 0x23F1
    unsigned char aThird[10];           // 0x23F2
    unsigned char nFourth;              // 0x23FC
    unsigned char aFourth[10];          // 0x23FD
    char pad2407;
};
#pragma pack(pop)

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_00000001414B0F00(Codec_1414B10F0* pCodec);   // 0x00000001414B0F00

struct Slot_1414B0D10;
extern Slot_1414B0D10 g_0000000141C5BC00[];   // 0x0000000141C5BC00

// What 0x1414B10F0 does to one.
static __forceinline void SetDefaults(Codec_1414B10F0* pCodec)
{
    if (!pCodec)
        return;
    pCodec->n64 = 9;
    if (pCodec->nVersion != 0)
    {
        switch (pCodec->nVersion)
        {
            case 1:
            pCodec->aFirst[0] = 0;
            pCodec->aFirst[1] = 0;
            pCodec->aFirst[2] = 0x40;
            break;
            case 2:
            pCodec->aFirst[0] = 0x40;
            pCodec->aFirst[1] = 0;
            pCodec->aFirst[2] = 0;
            break;
            case 3:
            pCodec->aFirst[0] = 0;
            pCodec->aFirst[1] = 0x40;
            pCodec->aFirst[2] = 0;
            break;
            case 4:
            pCodec->aFirst[0] = 0x20;
            pCodec->aFirst[1] = 0;
            pCodec->aFirst[2] = 0x20;
            break;
        }
        pCodec->aSecond[0] = 0;
        pCodec->aSecond[1] = 0;
        pCodec->aSecond[2] = 0;
    }
    pCodec->nThirdA = 3;
    pCodec->nThirdB = 5;
    pCodec->nFourth = 5;
    memset(pCodec->aThird, 0, sizeof(pCodec->aThird));
    memset(pCodec->aFourth, 0, sizeof(pCodec->aFourth));
    pCodec->n06 = 1;
    (*(pCodec->a0A + 0)) = 8;
    pCodec->a0A[1] = 0xB;
    pCodec->a0A[2] = 0;
    sub_00000001414B0F00(pCodec);
}

// Sets the defaults of all four.
// 0x00000001414B0E10
void sub_00000001414B0E10()
{
    for (int i = 0; i < 4; ++i)
        SetDefaults(&((Codec_1414B10F0*)g_0000000141C5BC00)[i]);
}
