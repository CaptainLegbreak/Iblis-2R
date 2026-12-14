struct UI
{
    char aUnk00[0xD0];
    void* group;                          // 0xD0
};

struct Widget_0000000140CCC790;

extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_0000000141DEB84C;   // 0x0000000141DEB84C
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_0000000140CCF390(Widget_0000000140CCC790* pObject);   // 0x0000000140CCF390
void sub_000000014065CCD0(void* p, bool b);   // 0x000000014065CCD0
void sub_0000000140CCD250(Widget_0000000140CCC790* pObject);   // 0x0000000140CCD250

// 0x0000000140CD03D0
void sub_0000000140CD03D0(Widget_0000000140CCC790* pObject, int nLevel)
{
    if (nLevel < 0)
        nLevel = 0;
    else if (nLevel > 3)
        nLevel = 3;
    if (g_0000000141DEB84C == nLevel)
        return;
    sub_000000014010F530(6, 0, 0, 0, false);
    g_0000000141DEB84C = nLevel;
    sub_0000000140CCF390(pObject);
    if (g_0000000141EBE4B7)
    {
        sub_000000014065CCD0(g_0000000141EF6910->group, true);
        sub_0000000140CCD250(pObject);
    }
}
