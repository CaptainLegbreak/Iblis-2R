// Game.cpp: while the BVT flag 0x142A233C4 is set and UI 0 is not open (0x1400C8240(0, true)), runs 0x1400D25E0(0)
// and opens UI 0 (0x1400C8240(1, false)). Written from the disassembly.

extern int g_0000000142A233C4;   // 0x0000000142A233C4
bool sub_00000001400C8240(bool bFirst, bool bSecond);   // 0x00000001400C8240
void sub_00000001400D25E0(int nValue);   // 0x00000001400D25E0

// 0x000000014008DFA0
void sub_000000014008DFA0()
{
    if (g_0000000142A233C4 && !sub_00000001400C8240(false, true))
    {
        sub_00000001400D25E0(0);
        sub_00000001400C8240(true, false);
    }
}
