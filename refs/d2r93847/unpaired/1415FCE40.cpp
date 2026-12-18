// Shuts down: when 0x143BF1900 is set and 0x143BF1908 exists, runs 0x1415FDA30 on it; clears 0x143BF1900 and
// returns 0. Written from the disassembly.

extern void* g_0000000143BF1900;   // 0x0000000143BF1900
extern void* g_0000000143BF1908;   // 0x0000000143BF1908
void sub_00000001415FDA30(void* pObject);   // 0x00000001415FDA30

// 0x00000001415FCE40
int sub_00000001415FCE40()
{
    if (g_0000000143BF1900 && g_0000000143BF1908)
        sub_00000001415FDA30(g_0000000143BF1908);
    g_0000000143BF1900 = nullptr;
    return 0;
}
