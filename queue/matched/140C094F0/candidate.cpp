struct Settings_140C094F0
{
    char pad0[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x1C];
    int nFirst;            // 0x30
    int nSecond;           // 0x34
};

struct Manager_C84210
{
    char pad0[0x800];
    char tEntry[0x80];     // 0x800
};

Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
struct Object_140C10430;
Settings_140C094F0* sub_0000000140C10430(Object_140C10430* p);   // 0x0000000140C10430

extern int g_0000000141D265A0;   // 0x0000000141D265A0
extern int g_0000000141D26560;   // 0x0000000141D26560

// 0x0000000140C094F0
void sub_0000000140C094F0()
{
    Settings_140C094F0* pSettings = sub_0000000140C10430((Object_140C10430*)(sub_0000000140C088E0()->tEntry));
    pSettings->nFirst = g_0000000141D265A0;
    pSettings->nFlags |= 8;
    pSettings->nSecond = g_0000000141D26560;
    pSettings->nFlags |= 0x10;
}
