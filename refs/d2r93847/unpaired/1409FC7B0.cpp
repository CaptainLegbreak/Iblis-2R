// Source/Fog/platform/PlatformServicesCom.cpp
// Platform services shutdown sequence. Written from the disassembly.

void sub_000000014122B190(void* pMember);   // 0x000000014122B190
extern unsigned char g_00000001434C4050[];   // 0x00000001434C4050
int sub_00000001409EDDB0();   // 0x00000001409EDDB0
void sub_0000000140077EE0();   // 0x0000000140077EE0
void sub_00000001409ED060();   // 0x00000001409ED060
void sub_00000001409EFDA0();   // 0x00000001409EFDA0

// 0x00000001409FC7B0
void sub_00000001409FC7B0()
{
    sub_000000014122B190(g_00000001434C4050);
    if (sub_00000001409EDDB0())
    {
        sub_0000000140077EE0();
    }

    sub_00000001409ED060();
    sub_00000001409EFDA0();
}
