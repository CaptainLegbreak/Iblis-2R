struct Buffer_140FCA9E0
{
	void* pData;   // +0x00
	int nSize;     // +0x08
	int nType;     // +0x0C
};

struct Target_140FCA9E0
{
	char pad00[0x10];
	int nId;   // +0x10
};

struct Owner_140FCA9E0
{
	char pad00[0x18];
	Target_140FCA9E0* pTarget;   // +0x18

	bool Upload(const Buffer_140FCA9E0* pBuffer);
};

void sub_0000000140805540(void* pData, int nId, int nSize);   // 0x0000000140805540

// 0x0000000140FCA9E0
bool Owner_140FCA9E0::Upload(const Buffer_140FCA9E0* pBuffer)
{
	if (pTarget && pBuffer->pData && pBuffer->nSize && pBuffer->nType == 4)
	{
		sub_0000000140805540(pBuffer->pData, pTarget->nId, pBuffer->nSize);
		return true;
	}
	return false;
}
