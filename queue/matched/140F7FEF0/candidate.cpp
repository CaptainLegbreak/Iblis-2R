void* sub_0000000140F801A0(void* pThis, void* pArg);   // 0x0000000140F801A0
struct Settings_1407EED70;
void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

// 0x0000000140F7FEF0
void* sub_0000000140F7FEF0(void* pThis, void* pArg, void* pValue)
{
	sub_0000000140F801A0(pThis, pArg);
	sub_00000001407EED70((Settings_1407EED70*)pThis, (const Settings_1407EED70*)pValue);
	return pThis;
}
