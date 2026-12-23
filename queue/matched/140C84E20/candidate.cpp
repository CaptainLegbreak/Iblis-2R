struct Settings_140C84E20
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

Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
struct Object_140C8BD60;
Settings_140C84E20* sub_0000000140C8BD60(Object_140C8BD60* p);   // 0x0000000140C8BD60

extern int g_0000000141E15820;   // 0x0000000141E15820
extern int g_0000000141E157E0;   // 0x0000000141E157E0

// 0x0000000140C84E20
void sub_0000000140C84E20()
{
    Settings_140C84E20* pSettings = sub_0000000140C8BD60((Object_140C8BD60*)(sub_0000000140C84210()->tEntry));
    pSettings->nFirst = g_0000000141E15820;
    pSettings->nFlags |= 8;
    pSettings->nSecond = g_0000000141E157E0;
    pSettings->nFlags |= 0x10;
}
