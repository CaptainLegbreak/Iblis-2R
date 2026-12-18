// The file system controller 0x1434CF018, logging (level 3) when it is used outside kr_file's initialization
// scope. Written from the disassembly.

extern void* g_00000001434CF018;   // 0x00000001434CF018
extern int g_00000001427DA138;   // 0x00000001427DA138
void sub_0000000140A3D710(int nLevel, int nCategory, const char* szMessage);   // 0x0000000140A3D710

// 0x0000000140A6C9A0
void* sub_0000000140A6C9A0()
{
    if (!g_00000001434CF018)
        sub_0000000140A3D710(3, g_00000001427DA138, "Accessing file system controller outside kr_file's valid initialization scope.");
    return g_00000001434CF018;
}
