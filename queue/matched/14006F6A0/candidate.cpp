// When the feature is on, finds the first table entry of kind 0x100 with a state below 2 and hands it on.
bool sub_000000014006EFD0();   // 0x000000014006EFD0
extern int g_0000000141C79064;   // 0x0000000141C79064
extern char g_00000001418FA580[];   // 0x00000001418FA580

#pragma pack(push, 2)
struct Entry14006F6A0
{
    char unk0x00[0x04];
    unsigned short nKind;    // 0x04
    unsigned int nState;     // 0x06
};
#pragma pack(pop)

bool sub_000000014012A330(Entry14006F6A0* pEntry, int nUnused, int nFlags);   // 0x000000014012A330

// 0x000000014006F6A0
bool sub_000000014006F6A0()
{
    if (!sub_000000014006EFD0() || !g_0000000141C79064)
        return false;
    int nUnused;
    Entry14006F6A0* pEntries = (Entry14006F6A0*)g_00000001418FA580;
    for (int i = 0; i < 138; ++i)
    {
        Entry14006F6A0* pEntry = &pEntries[i];
        if (pEntry->nKind == 0x100 && pEntry->nState < 2)
            return sub_000000014012A330(pEntry, nUnused, 0);
    }
    return false;
}
