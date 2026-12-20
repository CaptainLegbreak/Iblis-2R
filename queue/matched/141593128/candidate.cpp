// Ported by tools/clone_port.py from the verified 0x00000001400881B0 (sub_00000001400881B0): the same code once relocations are masked.
extern char g_00000001415EE280[];   // 0x00000001415EE280
extern char g_00000001415EE380[];   // 0x00000001415EE380
extern "C" void __acrt_execute_initializers(void* pA, void* pB);

// 0x0000000141593128
void sub_0000000141593128()
{
    __acrt_execute_initializers(g_00000001415EE280, g_00000001415EE380);
}
