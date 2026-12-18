// Spins (0x14121BC10 with 1, a yield/sleep) until the flag at +0x450 is set. Written from the disassembly.

struct sub_00000001412204E0_Self
{
    char _unk0x000[0x450];
    bool bReady;                                     // +0x450
};

void sub_000000014121BC10(int nMilliseconds);   // 0x000000014121BC10

// 0x00000001412204E0
void sub_00000001412204E0(sub_00000001412204E0_Self* pSelf)
{
    while (!pSelf->bReady)
    {
        sub_000000014121BC10(1);
    }
}
