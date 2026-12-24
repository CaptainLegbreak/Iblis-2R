void* sub_0000000140EFBE70(void* pThis, void* pArg);   // 0x0000000140EFBE70
struct Settings_140EFC080;
void sub_0000000140EFC080(Settings_140EFC080* pThis, Settings_140EFC080* pOther);   // 0x0000000140EFC080

// 0x0000000140F17E20
void* sub_0000000140F17E20(void* pThis, void* pArg, void* pValue)
{
	sub_0000000140EFBE70(pThis, pArg);
	sub_0000000140EFC080((Settings_140EFC080*)pThis, (Settings_140EFC080*)pValue);
	return pThis;
}
