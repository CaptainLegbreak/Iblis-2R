void* sub_0000000140752630(void* pSource);   // 0x0000000140752630

// 0x00000001405DB580
bool sub_00000001405DB580(void** ppResult, void* pSource)
{
	if (pSource)
	{
		void* pResult = sub_0000000140752630(pSource);
		if (pResult)
		{
			*ppResult = pResult;
			return true;
		}
	}
	return false;
}
