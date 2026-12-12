extern char g_0000000141D0B630[];   // 0x0000000141D0B630

void sub_00000001408DD8A0(void* pObject, int bValue);   // 0x00000001408DD8A0

// 0x00000001400A8110
void sub_00000001400A8110(void* pUnused, int* pValue)
{
    sub_00000001408DD8A0(g_0000000141D0B630, *pValue != 0);
}
