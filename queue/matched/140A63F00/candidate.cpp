// Releases the global object (if any) and clears it together with its count; always succeeds.
void sub_0000000140A64060(void* pObject);   // 0x0000000140A64060
struct Root_140A62BD0;
extern Root_140A62BD0* g_0000000141CFBE70;   // 0x0000000141CFBE70
extern int g_0000000141CFBE78;   // 0x0000000141CFBE78

// 0x0000000140A63F00
bool sub_0000000140A63F00()
{
    if (g_0000000141CFBE70)
        sub_0000000140A64060(g_0000000141CFBE70);
    g_0000000141CFBE70 = nullptr;
    g_0000000141CFBE78 = 0;
    return true;
}
