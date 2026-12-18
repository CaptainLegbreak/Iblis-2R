// 0x000000014010A950  D2Client\src\UI\npcmenu.cpp
// D2R-only: clears the flag at 0x142A486A0, runs 0x140197BD0 for the value, and with the second argument set also
// runs 0x14010DE80 for the current value at 0x142A4875C; always returns false. Written from the disassembly.

extern bool g_0000000142A486A0;   // 0x0000000142A486A0
extern int g_0000000142A4875C;   // 0x0000000142A4875C

void sub_0000000140197BD0(int nArg, int nValue);   // 0x0000000140197BD0
void sub_000000014010DE80(int nValue);   // 0x000000014010DE80

// 0x000000014010A950
bool sub_000000014010A950(int nValue, int bRefresh)
{
    g_0000000142A486A0 = false;
    sub_0000000140197BD0(0, nValue);
    if (bRefresh)
        sub_000000014010DE80(g_0000000142A4875C);

    return false;
}
