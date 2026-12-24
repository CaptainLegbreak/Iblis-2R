// When the feature is on, finds the first table entry of kind 0x100 with a state below 2 and hands it on.
bool sub_000000014006EFD0();   // 0x000000014006EFD0
extern int g_0000000141C79064;   // 0x0000000141C79064
extern char g_00000001418FA580[];   // 0x00000001418FA580

#pragma pack(push, 2)
struct Entry14006F640
{
    unsigned int nKey;       // 0x00
    unsigned short nKind;    // 0x04
    unsigned int nState;     // 0x06
};
#pragma pack(pop)

bool sub_000000014012A490(const unsigned* key, void*, bool manual);   // 0x000000014012A490

// 0x000000014006F640
bool sub_000000014006F640()
{
    if (!sub_000000014006EFD0() || !g_0000000141C79064)
        return false;
    Entry14006F640* pEntries = (Entry14006F640*)g_00000001418FA580;
    for (int i = 0; i < 138; ++i)
    {
        Entry14006F640* pEntry = &pEntries[i];
        if (pEntry->nKind == 0x100 && pEntry->nState < 2)
            return sub_000000014012A490(&pEntry->nKey, nullptr, true);   // must fail: a real third argument
    }
    return false;
}
