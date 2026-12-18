// A global's dynamic initializer, written as a plain function: 0x1434384A0 = cosf(0x1434384A4).

extern "C" float __cdecl cosf(float fValue);   // 0x00000001412E5290
extern float g_00000001434384A0;   // 0x00000001434384A0
extern float g_00000001434384A4;   // 0x00000001434384A4

// 0x0000000140043420
void sub_0000000140043420()
{
    g_00000001434384A0 = cosf(g_00000001434384A4);
}
