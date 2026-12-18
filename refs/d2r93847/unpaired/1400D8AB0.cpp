// Parses the first argument string (0x1412DA3A4) into the global 0x14229F4BC.

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
extern int g_000000014229F4BC;   // 0x000000014229F4BC

// 0x00000001400D8AB0
void sub_00000001400D8AB0(const char** pArgs)
{
    g_000000014229F4BC = sub_00000001412DA3A4(*pArgs);
}
