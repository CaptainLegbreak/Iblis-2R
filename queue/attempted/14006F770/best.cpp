#pragma pack(push, 2)
struct Entry_14012F2B0
{
    unsigned short n00;                  // 0x00
    unsigned short n02;                  // 0x02
    unsigned short nId;                  // 0x04
    unsigned int nCount;                 // 0x06
};
#pragma pack(pop)

struct Arg_14006F770
{
    char unk0x00[0x10];
    int nBits;                           // 0x10
};

bool sub_000000014006EFD0();   // 0x000000014006EFD0
bool sub_000000014012A490(Entry_14012F2B0* pEntry, void* pUnused, bool bFlag);   // 0x000000014012A490
extern int g_0000000141C79064;   // 0x0000000141C79064
extern Entry_14012F2B0 g_00000001418FA580[];   // 0x00000001418FA580
// iblis: differs read here as its 10-byte entries; the copy only moves the bytes

// 0x000000014006F770
bool sub_000000014006F770(Arg_14006F770* pArg)
{
    if (!sub_000000014006EFD0() || !g_0000000141C79064)
        return false;
    unsigned short nId;
    if (pArg->nBits == 8)
        nId = 0x101;
    else if (pArg->nBits == 0x10)
        nId = 0x102;
    else
        return false;
    for (Entry_14012F2B0* pEntry = g_00000001418FA580; pEntry < g_00000001418FA580 + 0x564 / sizeof(Entry_14012F2B0); ++pEntry)
    {
        if (pEntry->nId == nId && pEntry->nCount < 2)
            return sub_000000014012A490(pEntry, nullptr, false);
    }
    return false;
}
