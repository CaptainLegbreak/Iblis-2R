// Written by port/gen3.py from the disassembly.

struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern const char g_00000001416A80A8[];   // 0x00000001416A80A8
extern void* g_000000014252AA30;   // 0x000000014252AA30

// 0x0000000141546640
void sub_0000000141546640()
{
    g_000000014252AA30 = (char*)g_00000001416A80A8;
    ((Object_1405F5EB0*)(&g_000000014252AA30))->sub_00000001405F5EB0();
}
