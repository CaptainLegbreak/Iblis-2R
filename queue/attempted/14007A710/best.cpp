#pragma pack(push, 2)
struct Entry_14015A2D0
{
    unsigned short n00;                  // 0x00
    unsigned short n02;                  // 0x02
    unsigned short nId;                  // 0x04
    unsigned int nCount;                 // 0x06
};
#pragma pack(pop)

struct Arg_14007A710
{
    char unk0x00[0x10];
    int nBits;                           // 0x10
};

bool sub_0000000140079D20();   // 0x0000000140079D20
bool sub_00000001401553B0(Entry_14015A2D0* pEntry, void* pUnused, bool bFlag);   // 0x00000001401553B0
extern int g_0000000141D68288;   // 0x0000000141D68288
extern Entry_14015A2D0 g_00000001419E95F0[];   // 0x00000001419E95F0
// iblis: differs read here as its 10-byte entries; the copy only moves the bytes

// 0x000000014007A710
bool sub_000000014007A710(Arg_14007A710* pArg)
{
    if (!sub_0000000140079D20() || !g_0000000141D68288)
        return false;
    unsigned short nId;
    if (pArg->nBits == 8)
        nId = 0x101;
    else if (pArg->nBits == 0x10)
        nId = 0x102;
    else
        return false;
    for (Entry_14015A2D0* pEntry = g_00000001419E95F0; pEntry < g_00000001419E95F0 + 0x564 / sizeof(Entry_14015A2D0); ++pEntry)
    {
        if (pEntry->nId == nId && pEntry->nCount < 2)
            return sub_00000001401553B0(pEntry, nullptr, false);
    }
    return false;
}
