struct Entry
{
    char pad0[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x1C];
    int nFirst;            // 0x30
    int nSecond;           // 0x34
};

struct Manager_C84210
{
    char pad0[0x880];
    char tEntry[0x80];     // 0x880
};

Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
struct Owner;
Entry* sub_00000001404E91A0(Owner*self);   // 0x00000001404E91A0

extern int g_0000000141E15820;   // 0x0000000141E15820
extern int g_0000000141E157E0;   // 0x0000000141E157E0

// 0x0000000140C84E60
void sub_0000000140C84E60()
{
    Entry* pSettings = sub_00000001404E91A0((Owner*)(sub_0000000140C84210()->tEntry));
    pSettings->nFirst = g_0000000141E15820;
    pSettings->nFlags |= 8;
    pSettings->nSecond = g_0000000141E157E0;
    pSettings->nFlags |= 0x10;
}
