// Ported by tools/clone_port.py from the verified 0x00000001400881B0 (sub_00000001400881B0): the same code once relocations are masked.
extern char g_00000001415EE380[];   // 0x00000001415EE380
void sub_00000001415A1E0C(const char* szFormat, ...);   // 0x00000001415A1E0C

// 0x0000000141593128
void sub_0000000141593128()
{
    sub_00000001415A1E0C("Working in: %s", g_00000001415EE380);
}
