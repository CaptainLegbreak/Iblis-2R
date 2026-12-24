struct Resource_140A65D20
{
	virtual ~Resource_140A65D20();
};

struct Holder_140A65D20
{
	char pad00[0x8];
	unsigned char nFlags;              // +0x08
	char pad09[0x48 - 0x9];
	Resource_140A65D20* pResource;     // +0x48

	void Release();
};

// 0x0000000140A65D20
void Holder_140A65D20::Release()
{
	if (nFlags & 0x20)
	{
		delete pResource;
		pResource = nullptr;
	}
}
