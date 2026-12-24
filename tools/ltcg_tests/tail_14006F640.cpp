// When the feature is on, finds the first table entry of kind 0x100 with a state below 2 and hands it on.
bool sub_000000014006EFD0();   // 0x000000014006EFD0
extern int g_0000000141C79064;   // 0x0000000141C79064

#pragma pack(push, 2)
struct Binding
{
    unsigned int action;    //  0x00
    unsigned short key;     // 0x04
    unsigned int mode;      // 0x06
};
#pragma pack(pop)
extern Binding g_00000001418FA580[];   // 0x00000001418FA580

bool sub_000000014012A490(const unsigned* key, void*, bool manual);   // 0x000000014012A490

// 0x000000014006F640
bool sub_000000014006F640()
{
    if (!sub_000000014006EFD0() || !g_0000000141C79064)
        return false;
    Binding* pEntries = g_00000001418FA580;
    for (int i = 0; i < 138; ++i)
    {
        Binding* pEntry = &pEntries[i];
        if (pEntry->key == 0x100 && pEntry->mode < 2)
            return sub_000000014012A490(&pEntry->action, nullptr, false);
    }
    return false;
}
