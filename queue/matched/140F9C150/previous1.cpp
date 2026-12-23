void* sub_0000000140F801A0(void* pThis, void* pArg);   // 0x0000000140F801A0
void sub_0000000140F803B0(void* pThis, void* pValue);   // 0x0000000140F803B0

// 0x0000000140F9C150
void* sub_0000000140F9C150(void* pThis, void* pArg, void* pValue)
{
	sub_0000000140F801A0(pThis, pArg);
	sub_0000000140F803B0(pThis, pValue);
	return pThis;
}
