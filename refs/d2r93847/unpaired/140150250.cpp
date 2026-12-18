// Runs 0x140151C40 for 0 and 1 with the busy flag 0x142A889C8 set around it. Written from the disassembly.

extern int g_0000000142A889C8;   // 0x0000000142A889C8
void sub_0000000140151C40(int nIndex);   // 0x0000000140151C40

// 0x0000000140150250
void sub_0000000140150250()
{
    g_0000000142A889C8 = 1;
    sub_0000000140151C40(0);
    sub_0000000140151C40(1);
    g_0000000142A889C8 = 0;
}
