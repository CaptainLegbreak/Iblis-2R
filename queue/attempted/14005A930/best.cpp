// Builds a four-character code from "OSI" into a global.
extern unsigned int g_0000000141EBD5E8;   // 0x0000000141EBD5E8

// 0x000000014005A930
void sub_000000014005A930(void* pUnused, int nUnused)
{
    for (const char* p = "OSI"; *p; ++p)
        g_0000000141EBD5E8 = (g_0000000141EBD5E8 << 8) | *p;
}
