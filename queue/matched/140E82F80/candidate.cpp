void* sub_0000000140E832A0(void* pThis, void* pArg);   // 0x0000000140E832A0
struct Settings_140E837C0;
void sub_0000000140E837C0(Settings_140E837C0* pThis, Settings_140E837C0* pOther);   // 0x0000000140E837C0

// 0x0000000140E82F80
void* sub_0000000140E82F80(void* pThis, void* pArg, void* pValue)
{
	sub_0000000140E832A0(pThis, pArg);
	sub_0000000140E837C0((Settings_140E837C0*)pThis, (Settings_140E837C0*)pValue);
	return pThis;
}
