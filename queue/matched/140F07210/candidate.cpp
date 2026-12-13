void* sub_0000000140F075D0(void* pThis, void* pArg);   // 0x0000000140F075D0
void sub_00000001407EED70(void* pThis, void* pValue);   // 0x00000001407EED70

// 0x0000000140F07210
void* sub_0000000140F07210(void* pThis, void* pArg, void* pValue)
{
	sub_0000000140F075D0(pThis, pArg);
	sub_00000001407EED70(pThis, pValue);
	return pThis;
}
