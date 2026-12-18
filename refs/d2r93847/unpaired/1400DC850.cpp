// Applies a window-mode setting: 0x140901E50(mode == 0), then 0x1401B9830(mode == 2). Written from the disassembly.

void sub_0000000140901E50(int bValue);   // 0x0000000140901E50
void sub_00000001401B9830(int bValue);   // 0x00000001401B9830

// 0x00000001400DC850
void sub_00000001400DC850(void* pUnused, const int* pMode)
{
    const int nMode = *pMode;
    sub_0000000140901E50(nMode == 0);
    sub_00000001401B9830(nMode == 2);
}
