struct UI
{
    char aUnk00[0xD0];
    void* group;                          // 0xD0
};

struct Widget_0000000140C51770;

extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141CFC620;   // 0x0000000141CFC620
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_0000000140C54310(Widget_0000000140C51770* pObject);   // 0x0000000140C54310
void sub_00000001405ED370(void* p, bool b);   // 0x00000001405ED370
void sub_0000000140C52170(Widget_0000000140C51770* pObject);   // 0x0000000140C52170

// 0x0000000140C55350
void sub_0000000140C55350(Widget_0000000140C51770* pObject, int nLevel)
{
    if (nLevel < 0)
        nLevel = 0;
    else if (nLevel > 3)
        nLevel = 3;
    if (g_0000000141CFC620 == nLevel)
        return;
    sub_00000001400F0180(6, 0, 0, 0, false);
    g_0000000141CFC620 = nLevel;
    sub_0000000140C54310(pObject);
    if (g_0000000141DCF25F)
    {
        sub_00000001405ED370(g_0000000141E076A8->group, true);
        sub_0000000140C52170(pObject);
    }
}
