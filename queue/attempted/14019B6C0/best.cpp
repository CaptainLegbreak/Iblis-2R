struct Id_14019B6C0
{
	unsigned long long nValue;
	unsigned long long nExtra;

	Id_14019B6C0() : nValue(0) {}
};

struct Object_14019B6C0
{
	char pad00[0x52];
	bool bDetached;        // +0x52
	char pad53[0x1D];
	Id_14019B6C0 tId;      // +0x70

	unsigned int GetHighId();
};

// 0x000000014019B6C0
unsigned int Object_14019B6C0::GetHighId()
{
	Id_14019B6C0 tCopy;
	if (!bDetached)
	{
		tCopy = tId;
	}
	unsigned long long nValue = *(volatile unsigned long long*)&tCopy.nValue;
	return (unsigned int)(nValue >> 32);
}
