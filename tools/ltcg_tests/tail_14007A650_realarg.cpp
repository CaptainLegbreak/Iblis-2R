// When the feature is on, finds the first table entry of kind 0x100 with a state below 2 and hands it on.
bool sub_0000000140079D20();   // 0x0000000140079D20
extern int g_0000000141D68288;   // 0x0000000141D68288
extern char g_00000001419E95F0[];   // 0x00000001419E95F0

#pragma pack(push, 2)
struct Entry14007A650
{
    unsigned int nKey;       // 0x00
    unsigned short nKind;    // 0x04
    unsigned int nState;     // 0x06
};
#pragma pack(pop)

bool sub_0000000140155510(const unsigned* key, void*, bool manual);   // 0x0000000140155510

// 0x000000014007A650
bool sub_000000014007A650()
{
    if (!sub_0000000140079D20() || !g_0000000141D68288)
        return false;
    Entry14007A650* pEntries = (Entry14007A650*)g_00000001419E95F0;
    for (int i = 0; i < 138; ++i)
    {
        Entry14007A650* pEntry = &pEntries[i];
        if (pEntry->nKind == 0x100 && pEntry->nState < 2)
            return sub_0000000140155510(&pEntry->nKey, nullptr, true);   // must fail: a real third argument
    }
    return false;
}
