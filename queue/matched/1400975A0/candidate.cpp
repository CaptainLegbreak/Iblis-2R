extern char g_0000000141C1C460[];   // 0x0000000141C1C460

void sub_000000014086C3A0(void* pObject, int bValue);   // 0x000000014086C3A0

// 0x00000001400975A0
void sub_00000001400975A0(void* pUnused, int* pValue)
{
    sub_000000014086C3A0(g_0000000141C1C460, *pValue != 0);
}
