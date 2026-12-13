struct Vector3_140EDB450
{
	float fX;
	float fY;
	float fZ;
};

struct Box_140EDB450
{
	float aMin[3];   // +0x00
	float aMax[3];   // +0x0C

	Vector3_140EDB450* GetSize(Vector3_140EDB450* pSize) const;
};

// 0x0000000140EDB450
Vector3_140EDB450* Box_140EDB450::GetSize(Vector3_140EDB450* pSize) const
{
	pSize->fX = aMax[0] - aMin[0];
	pSize->fY = aMax[1] - aMin[1];
	pSize->fZ = aMax[2] - aMin[2];
	return pSize;
}
