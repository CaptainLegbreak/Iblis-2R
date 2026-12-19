
struct Panel_1405FA020
{
    char pad0[0x158];   // 0x000
    int nState;         // 0x158
    unsigned char nFlags15C;    // 0x15C
    char pad15D[3];     // 0x15D
    bool bDirty;        // 0x160
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Panel_1405FA020* sub_0000000140872460();   // 0x0000000140872460

extern int g_0000000141A88E00;   // 0x0000000141A88E00
extern int g_0000000141A88E04;   // 0x0000000141A88E04

// 0x00000001405FA020
void sub_00000001405FA020()
{
    sub_000000014085BA30();
    Panel_1405FA020* pPanel = sub_0000000140872460();
    if (pPanel && !(pPanel->nFlags15C & 1))
    {
        int nValue = g_0000000141A88E04 ? g_0000000141A88E00 : 0;
        pPanel->bDirty = true;
        pPanel->nState = nValue == 0;
    }
}
