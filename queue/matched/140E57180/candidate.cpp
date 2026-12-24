struct Vector3_140E57180
{
	float fX;
	float fY;
	float fZ;
};

struct Box_140E57180
{
	float aMin[3];   // +0x00
	float aMax[3];   // +0x0C

	Vector3_140E57180* GetSize(Vector3_140E57180* pSize) const;
};

// 0x0000000140E57180
Vector3_140E57180* Box_140E57180::GetSize(Vector3_140E57180* pSize) const
{
	pSize->fX = aMax[0] - aMin[0];
	pSize->fY = aMax[1] - aMin[1];
	pSize->fZ = aMax[2] - aMin[2];
	return pSize;
}
