
struct Panel_14058B1F0
{
    char pad0[0x158];   // 0x000
    int nState;         // 0x158
    unsigned char nFlags15C;    // 0x15C
    char pad15D[3];     // 0x15D
    bool bDirty;        // 0x160
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Panel_14058B1F0* sub_0000000140801220();   // 0x0000000140801220

extern int g_0000000141999C28;   // 0x0000000141999C28
extern int g_0000000141999C2C;   // 0x0000000141999C2C

// 0x000000014058B1F0
void sub_000000014058B1F0()
{
    sub_00000001407EA880();
    Panel_14058B1F0* pPanel = sub_0000000140801220();
    if (pPanel && !(pPanel->nFlags15C & 1))
    {
        int nValue = g_0000000141999C2C ? g_0000000141999C28 : 0;
        pPanel->bDirty = true;
        pPanel->nState = nValue == 0;
    }
}
