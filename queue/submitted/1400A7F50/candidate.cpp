extern void* g_0000000141F26598;   // 0x0000000141F26598
void sub_0000000140BB5C30(void* pObj, bool bEnable);   // 0x0000000140BB5C30

// 0x00000001400A7F50
void sub_00000001400A7F50(void* pUnused, const int* pValue)
{
    sub_0000000140BB5C30(g_0000000141F26598, *pValue != 0);
}
