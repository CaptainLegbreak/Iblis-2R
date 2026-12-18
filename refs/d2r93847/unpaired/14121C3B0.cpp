// Exit-time cleanup by the init flags 0x143562A50: bit 0 runs 0x14121AE90, bit 1 deletes the log lock; then the
// flags are cleared. Written from the disassembly.

extern unsigned int g_0000000143562A50;   // 0x0000000143562A50
void sub_000000014121AE90();   // 0x000000014121AE90
void sub_0000000140078D20_DeleteLock();   // 0x0000000140078D20
// iblis: differs called here with no argument set up (rcx is whatever the previous code left)

// 0x000000014121C3B0
void sub_000000014121C3B0()
{
    if (g_0000000143562A50 & 1)
        sub_000000014121AE90();
    if (g_0000000143562A50 & 2)
        sub_0000000140078D20_DeleteLock();
    g_0000000143562A50 = 0;
}
