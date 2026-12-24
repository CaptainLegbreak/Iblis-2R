void* sub_0000000140E83520(void* pThis, void* pArg);   // 0x0000000140E83520
struct Settings_14077DC50;
void sub_000000014077DC50(Settings_14077DC50* pThis, const Settings_14077DC50* pOther);   // 0x000000014077DC50

// 0x0000000140E82F30
void* sub_0000000140E82F30(void* pThis, void* pArg, void* pValue)
{
	sub_0000000140E83520(pThis, pArg);
	sub_000000014077DC50((Settings_14077DC50*)pThis, (const Settings_14077DC50*)pValue);
	return pThis;
}
