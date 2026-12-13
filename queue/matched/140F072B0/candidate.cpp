void* sub_0000000140F075D0(void* pThis, void* pArg);   // 0x0000000140F075D0
void sub_0000000140F07AF0(void* pThis, void* pValue);   // 0x0000000140F07AF0

// 0x0000000140F072B0
void* sub_0000000140F072B0(void* pThis, void* pArg, void* pValue)
{
	sub_0000000140F075D0(pThis, pArg);
	sub_0000000140F07AF0(pThis, pValue);
	return pThis;
}
