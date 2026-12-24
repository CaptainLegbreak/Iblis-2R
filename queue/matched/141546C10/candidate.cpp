// Written by port/gen3.py from the disassembly.

struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern const char g_00000001416A8F40[];   // 0x00000001416A8F40
extern void* g_000000014252ADC8;   // 0x000000014252ADC8

// 0x0000000141546C10
void sub_0000000141546C10()
{
    g_000000014252ADC8 = (char*)g_00000001416A8F40;
    ((Object_1405F5EB0*)(&g_000000014252ADC8))->sub_00000001405F5EB0();
}
