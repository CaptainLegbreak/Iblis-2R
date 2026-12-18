// A global's dynamic initializer, written as a plain function: 0x1434384C0 = cosf(0x1434384C4).

extern "C" float __cdecl cosf(float fValue);   // 0x00000001412E5290
extern float g_00000001434384C0;   // 0x00000001434384C0
extern float g_00000001434384C4;   // 0x00000001434384C4

// 0x00000001400433D0
void sub_00000001400433D0()
{
    g_00000001434384C0 = cosf(g_00000001434384C4);
}
