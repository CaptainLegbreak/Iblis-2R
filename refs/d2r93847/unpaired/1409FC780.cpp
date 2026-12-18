// Source/Fog/platform/PlatformServicesCom.cpp
// Platform services startup step. Written from the disassembly.

bool sub_000000014122B180(void* pMember);   // 0x000000014122B180
void sub_000000014122B190(void* pMember);   // 0x000000014122B190
extern unsigned char g_00000001434C4068[];   // 0x00000001434C4068
void sub_00000001409ED0A0();   // 0x00000001409ED0A0
void sub_00000001409EFD60();   // 0x00000001409EFD60

// 0x00000001409FC780
void sub_00000001409FC780()
{
    if (sub_000000014122B180(g_00000001434C4068))
    {
        sub_000000014122B190(g_00000001434C4068);
    }

    sub_00000001409ED0A0();
    sub_00000001409EFD60();
}
