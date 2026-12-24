// Ported by tools/clone_port.py from the verified 0x0000000140079360 (sub_0000000140079360): the same code once relocations are masked.
extern char g_0000000141560280[];   // 0x0000000141560280
extern char g_0000000141560380[];   // 0x0000000141560380
extern "C" void __acrt_execute_initializers(void* pA, void* pB);

// 0x0000000141504A68
void sub_0000000141504A68()
{
    __acrt_execute_initializers(g_0000000141560280, g_0000000141560380);
}
