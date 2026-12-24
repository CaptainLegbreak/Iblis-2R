// Builds a four-character code from "OSI" into a global.
extern unsigned int g_0000000141DCE174;   // 0x0000000141DCE174

// 0x000000014005A810
void sub_000000014005A810(void* pUnused, int nUnused)
{
    for (const char* p = "OSI"; *p; ++p)
        g_0000000141DCE174 = (g_0000000141DCE174 << 8) | *p;
}
