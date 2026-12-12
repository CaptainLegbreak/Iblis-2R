struct Resource_140ADFAB0
{
	virtual ~Resource_140ADFAB0();
};

struct Holder_140ADFAB0
{
	char pad00[0x8];
	unsigned char nFlags;              // +0x08
	char pad09[0x48 - 0x9];
	Resource_140ADFAB0* pResource;     // +0x48

	void Release();
};

// 0x0000000140ADFAB0
void Holder_140ADFAB0::Release()
{
	if (nFlags & 0x20)
	{
		delete pResource;
		pResource = nullptr;
	}
}
