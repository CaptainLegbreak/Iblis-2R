void* sub_00000001407C3200(void* pSource);   // 0x00000001407C3200

// 0x000000014064AD30
bool sub_000000014064AD30(void** ppResult, void* pSource)
{
	if (pSource)
	{
		void* pResult = sub_00000001407C3200(pSource);
		if (pResult)
		{
			*ppResult = pResult;
			return true;
		}
	}
	return false;
}
