struct Buffer_140F46710
{
	void* pData;   // +0x00
	int nSize;     // +0x08
	int nType;     // +0x0C
};

struct Target_140F46710
{
	char pad00[0x10];
	int nId;   // +0x10
};

struct Owner_140F46710
{
	char pad00[0x18];
	Target_140F46710* pTarget;   // +0x18

	bool Upload(const Buffer_140F46710* pBuffer);
};

void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

// 0x0000000140F46710
bool Owner_140F46710::Upload(const Buffer_140F46710* pBuffer)
{
	if (pTarget && pBuffer->pData && pBuffer->nSize && pBuffer->nType == 4)
	{
		sub_0000000140794420((unsigned int*)pBuffer->pData, pTarget->nId, pBuffer->nSize);
		return true;
	}
	return false;
}
