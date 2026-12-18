// Advances the setting 0x1400E0380 to the next of four values after 0x1400D3450's. Written from the disassembly.

int sub_00000001400D3450();   // 0x00000001400D3450
void* sub_00000001400E0380();   // 0x00000001400E0380
void sub_0000000140D2F020(void* pObject, int bValue);   // 0x0000000140D2F020

// 0x0000000140119E50
void sub_0000000140119E50()
{
    const int nNext = (sub_00000001400D3450() + 1) % 4;
    void* pSetting = sub_00000001400E0380();
    sub_0000000140D2F020(pSetting, nNext);
}
